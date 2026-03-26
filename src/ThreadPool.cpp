#include "ThreadPool.h"
#include <iostream>

ThreadPool::ThreadPool(int numThreads) : stop(false) {
    for (int i = 0; i < numThreads; i++) {
        workers.emplace_back([this] {
            while (true) {
                std::function<void()> job;
                {
                    std::unique_lock<std::mutex> lock(queueMutex);
                    condition.wait(lock, [this] {
                        return stop.load() || !jobQueue.empty();
                    });
                    if (stop.load() && jobQueue.empty()) return;
                    job = jobQueue.top().task;
                    jobQueue.pop();
                }
                job();
            }
        });
    }
}

ThreadPool::~ThreadPool() {
    stop.store(true);
    condition.notify_all();
    for (std::thread& worker : workers) {
        worker.join();
    }
}

void ThreadPool::enqueue(std::function<void()> task, int priority) {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        jobQueue.push({priority, task});
    }
    condition.notify_one();
}
