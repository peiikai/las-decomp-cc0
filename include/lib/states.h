#pragma once
// Helpers of the state code that all enemy classes share. Names are guesses.
#include <functional>
#include <memory>

struct Actor;
struct Object;

// A group of objects; every state function gets the one that its actor is in.
struct Context {
    void forEach(const std::function<bool(const std::shared_ptr<Object>&)>& f);              // 0xfa8f20: stops at false
    std::shared_ptr<Object> findFirst(std::function<bool(const std::shared_ptr<Object>&)> filter);   // 0xfa99f0
};

// The first object of class T that the filter accepts.
template <class T>
std::shared_ptr<T> find(Context& context, std::function<bool(const std::shared_ptr<T>&)> filter) {
    auto found = context.findFirst([filter](const std::shared_ptr<Object>& o) {
        auto p = dynamicPointerCast<T>(o);
        return p && filter(p);
    });
    return dynamicPointerCast<T>(found);
}

template <class T>
std::shared_ptr<T> find(Context& context) {
    return find<T>(context, [](const std::shared_ptr<T>&) { return true; });
}

inline bool isAlive(std::shared_ptr<Object> p) { return p && !(p->mFlags & Object::cDead); }

void finishStep(Context& context);               // 0x7cfcf0
void finishIfDone(Context& context);             // 0x7d0120
void finishAll(Context& context);                // 0x7cff10
