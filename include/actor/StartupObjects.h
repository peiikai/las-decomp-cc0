// Shapes of global objects as the start-up functions show them. What they really are is mostly unknown.
#pragma once
namespace per {
struct Deleted {                    // needs nothing at the start, is only destroyed at the end
    constexpr Deleted() : mObject(nullptr) {}
    ~Deleted();
    void* mObject;
};
struct Cleared {                    // two pointers, probably a std::shared_ptr
    Cleared() : mObject(nullptr), mCount(nullptr) {}
    ~Cleared();
    void *mObject, *mCount;
};
struct Built {                      // with a real constructor
    Built();
    ~Built();
    char _[16];
};
}
