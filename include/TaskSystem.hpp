#ifndef TASK_SYSTEM_HPP
#define TASK_SYSTEM_HPP

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>

class TaskSystem {
public:
    // Constructor: Starts the worker threads
    TaskSystem(size_t numThreads);

    // Destructor: Cleans up and stops threads
    ~TaskSystem();

    // Adds a new function to the queue
    void addTask(std::function<void()> task);

private:
    std::vector<std::thread> workers;        // The physical threads
    std::queue<std::function<void()>> tasks; // The job list
    
    std::mutex queue_mutex;                  // Prevents data corruption
    std::condition_variable cv;              // Signals workers
    bool stop;                               // Tells threads when to quit
};

#endif