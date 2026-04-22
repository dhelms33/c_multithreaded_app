#include "TaskSystem.hpp"

// Constructor
TaskSystem::TaskSystem(size_t numThreads) : stop(false) {
    for (size_t i = 0; i < numThreads; ++i) {
        workers.emplace_back([this] {
            while (true) {
                std::function<void()> task;
                {
                    // Wait for work or a stop signal
                    std::unique_lock<std::mutex> lock(this->queue_mutex);
                    this->cv.wait(lock, [this] {
                        return this->stop || !this->tasks.empty();
                    });

                    // Exit strategy for the thread
                    if (this->stop && this->tasks.empty()) return;

                    task = std::move(this->tasks.front());
                    this->tasks.pop();
                }
                // Run the task outside the lock!
                task();
            }
        });
    }
}

// Destructor
TaskSystem::~TaskSystem() {
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        stop = true;
    }
    cv.notify_all(); // Wake up everyone to finish their last tasks
    for (std::thread &worker : workers) {
        worker.join(); // Wait for each thread to finish
    }
}

// Add Task
void TaskSystem::addTask(std::function<void()> task) {
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        tasks.push(std::move(task));
    }
    cv.notify_one();
}