#pragma once

// Placeholder name: remembers that the player restarts after losing.
class RetryState {
public:
    RetryState();   // 0x009d3b0
    ~RetryState();  // 0x009d220
    static RetryState& instance() {
        static RetryState sInstance;  // 0x1ca1d70
        return sInstance;
    }

    char _00[8];
};
extern bool gIsRetry;  // 0x1cab18b
