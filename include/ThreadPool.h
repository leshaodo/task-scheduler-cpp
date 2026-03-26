#pragma once

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

struct Job {
    int priority;
    std::function<void()> task;

    bool operator<(const Job& other) const {
        return priority < other.priority;
    }
};

class ThreadPool {
public:
    ThreadPool(int numThreads);
    ~ThreadPool();
    void enqueue(std::function<void()> task, int priority = 0);

private:
    std::vector<std::thread> workers;
    std::priority_queue<Job> jobQueue;
    std::mutex queueMutex;
    std::condition_variable condition;
    std::atomic<bool> stop;
};
