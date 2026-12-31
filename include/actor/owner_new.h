#pragma once
// The memory for the owner in std::shared_ptr<T>(p, deleter): when there is none, the deleter runs and the exception goes on. Used by functions
// that are written by tools/lift.py, which does not know T; in code written by hand use the constructor of std::shared_ptr itself.
#include <new>

// The deleter does nothing: the object lives as long as the game.
inline __attribute__((always_inline)) void* ownerNew(unsigned long size) {
    try { return ::operator new(size); } catch (...) { throw; }
}
// The deleter is delete[].
inline __attribute__((always_inline)) void* ownerNew(unsigned long size, void* array) {
    try { return ::operator new(size); } catch (...) { ::operator delete[](array); throw; }
}
