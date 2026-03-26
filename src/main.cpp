#include <iostream>
#include <chrono>
#include <sstream>
#include "ThreadPool.h"
#include "Logger.h"

int main() {
    Logger::getInstance().log("Task Scheduler starting with 4 worker threads");
    ThreadPool pool(4);

    Logger::getInstance().log("Enqueueing low priority routine tasks (priority 1)");
    for (int i = 1; i <= 5; i++) {
        pool.enqueue([i] {
            std::ostringstream msg;
            msg << "[LOW] Routine task " << i << " started on thread " << std::this_thread::get_id();
            Logger::getInstance().log(msg.str());
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            std::ostringstream done;
            done << "[LOW] Routine task " << i << " completed";
            Logger::getInstance().log(done.str());
        }, 1);
    }

    Logger::getInstance().log("Enqueueing HIGH priority failover tasks (priority 10)");
    for (int i = 1; i <= 3; i++) {
        pool.enqueue([i] {
            std::ostringstream msg;
            msg << "[HIGH] Failover task " << i << " started on thread " << std::this_thread::get_id();
            Logger::getInstance().log(msg.str());
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            std::ostringstream done;
            done << "[HIGH] Failover task " << i << " completed";
            Logger::getInstance().log(done.str());
        }, 10);
    }

    std::this_thread::sleep_for(std::chrono::seconds(3));
    Logger::getInstance().log("All tasks completed. Shutting down.");
    return 0;
}
