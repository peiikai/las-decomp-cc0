#pragma once

// Placeholder names: an object that keeps a list of numbers and tells its listeners about each new one.
class TaskQueue {
public:
    TaskQueue();   // 0x0ecc6e0
    ~TaskQueue();  // 0x0ec04b0
    static TaskQueue& instance() {
        static TaskQueue sInstance;  // 0x1c971c0
        return sInstance;
    }
    void request(int id);  // 0x0eda1b0

    char _000[0x9b0];  // size unknown
};
