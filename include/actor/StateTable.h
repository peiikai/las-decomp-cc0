#pragma once
// The state machine of the actors that keep their states in a table (the class of families/lib/state_table.cpp).
#include <cstddef>
#include <functional>

#ifndef KEEP
#define KEEP __attribute__((used))
#endif

namespace per {
// The other form of the machine: a table of COUNT states. Each state is an object of its own or up to three member
// functions of the owner; mIsObject tells which (0x5fc00, 0x5fb60, 0x609a0 for 3 states).
template <class Owner> struct StateObject {
    virtual ~StateObject();
    virtual void enter(Owner* o);
    virtual void run(Owner* o);
    virtual void leave(Owner* o);
};
template <class Owner> union StateSlot {
    StateObject<Owner>* object;
    struct { void (Owner::*enter)(unsigned char previous); void (Owner::*run)(); void (Owner::*leave)(unsigned char next); };
    StateSlot() {}
};
// One bit for each state.
struct BitArray {
    unsigned char mBytes[8];
    bool operator[](unsigned i) const {
        unsigned char bit = 1 << (i % 8);
        unsigned char found = mBytes[i / 8] & bit;
        return found != 0;
    }
};
template <class Owner, int COUNT> struct TableMachine {
    virtual ~TableMachine();
    virtual unsigned char getCount() const;
    const char* nameOf(int i) const;             // 0x5e3c0, 0x4f950
    int mFrames;                                 // 0x8
    unsigned char mFlag, mState, mPrevious;      // 0xc, 0xd, 0xe
    std::function<void(unsigned char, const char*)> mOnChange;    // 0x10
    Owner* mOwner;                               // 0x40
    StateSlot<Owner> mSlots[COUNT];              // 0x48
    void* _slots;
    BitArray mIsObject;                          // 3 states: 0xe0
    const char* mNames[COUNT];                   // 3 states: 0xe8

    void enter(unsigned char previous) noexcept;
    void run() noexcept;
    void leave(unsigned char next) noexcept;
    void change(unsigned char state);
};
template <class Owner, int COUNT> KEEP void TableMachine<Owner, COUNT>::enter(unsigned char previous) noexcept {
    StateSlot<Owner>& slot = mSlots[mState];
    if (mIsObject[mState]) {
        if (slot.object) slot.object->enter(mOwner);
    } else {
        if (slot.enter) (mOwner->*slot.enter)(previous);
    }
    if (mOnChange) mOnChange(mState, mNames[mState]);
}
template <class Owner, int COUNT> KEEP void TableMachine<Owner, COUNT>::run() noexcept {
    const size_t state = mState;
    if (mIsObject[state]) {
        if (mSlots[state].object) mSlots[state].object->run(mOwner);
    } else {
        (mOwner->*mSlots[state].run)();
    }
}
template <class Owner, int COUNT> KEEP void TableMachine<Owner, COUNT>::leave(unsigned char next) noexcept {
    size_t state = mState;
    if (state == 0xff) return;
    if (mIsObject[state]) {
        if (mSlots[state].object) mSlots[state].object->leave(mOwner);
    } else {
        if (mSlots[state].leave) (mOwner->*mSlots[state].leave)(next);
    }
}
template <class Owner, int COUNT> KEEP void TableMachine<Owner, COUNT>::change(unsigned char state) {      // 0x250bd0
    leave(state);
    mPrevious = mState;
    mState = state;
    mFrames = 0;
    mFlag = 0;
    enter(mPrevious);
}
template <class Owner, int COUNT> KEEP const char* TableMachine<Owner, COUNT>::nameOf(int i) const {
    if (i < 0 || i >= getCount()) return nullptr;
    return mNames[i];
}
}
