// build: lto
// The state machine of the actors that keep their states in a table.
#include <cstddef>
#include <functional>

#define KEEP __attribute__((used))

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
    if (mIsObject[mState]) {
        if (mSlots[mState].object) mSlots[mState].object->run(mOwner);
    } else {
        (mOwner->*mSlots[mState].run)();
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
template <int N> struct Machinist { char _0[8]; };
template <int N> struct Changer { char _0[8]; };                 // the same with counts that suit change()

// Every number of states that the game uses gives code of its own.
#define MACHINES(n) template struct TableMachine<Machinist<n>, n>; template struct TableMachine<Machinist<n + 1>, n + 1>; \
    template struct TableMachine<Machinist<n + 2>, n + 2>; template struct TableMachine<Machinist<n + 3>, n + 3>;
MACHINES(1)
MACHINES(5)
MACHINES(9)
MACHINES(13)
MACHINES(17)
MACHINES(21)
MACHINES(25)
MACHINES(29)
MACHINES(33)
MACHINES(37)
MACHINES(41)
MACHINES(45)
#define CHANGERS(n) template void TableMachine<Changer<n>, n>::change(unsigned char); template void TableMachine<Changer<n + 1>, n + 1>::change(unsigned char); \
    template void TableMachine<Changer<n + 2>, n + 2>::change(unsigned char); template void TableMachine<Changer<n + 3>, n + 3>::change(unsigned char);
CHANGERS(1)
CHANGERS(5)
CHANGERS(9)
CHANGERS(13)
CHANGERS(17)
CHANGERS(21)
}

// Matched against the game (one address of each family):
// family 0x005fc00 _ZN3per12TableMachineINS_9MachinistILi3EEELi3EE5enterEh
// family 0x0052b90 _ZN3per12TableMachineINS_9MachinistILi4EEELi4EE5enterEh
// family 0x005fb60 _ZN3per12TableMachineINS_9MachinistILi3EEELi3EE5leaveEh
// family 0x0052af0 _ZN3per12TableMachineINS_9MachinistILi4EEELi4EE5leaveEh
// family 0x00609a0 _ZN3per12TableMachineINS_9MachinistILi3EEELi3EE3runEv
// family 0x0052a70 _ZN3per12TableMachineINS_9MachinistILi4EEELi4EE3runEv
// family 0x03711b0 _ZN3per12TableMachineINS_9MachinistILi2EEELi2EE5enterEh
// family 0x005e3c0 _ZNK3per12TableMachineINS_9MachinistILi3EEELi3EE6nameOfEi
// family 0x01ed9a0 _ZN3per12TableMachineINS_9MachinistILi15EEELi15EE5enterEh
// family 0x0259fb0 _ZN3per12TableMachineINS_9MachinistILi5EEELi5EE5enterEh
// family 0x004f950 _ZNK3per12TableMachineINS_9MachinistILi4EEELi4EE6nameOfEi
// family 0x026c130 _ZN3per12TableMachineINS_9MachinistILi13EEELi13EE5enterEh
// family 0x0371110 _ZN3per12TableMachineINS_9MachinistILi2EEELi2EE5leaveEh
// family 0x03717b0 _ZN3per12TableMachineINS_9MachinistILi2EEELi2EE3runEv
// family 0x082dab0 _ZN3per12TableMachineINS_9MachinistILi6EEELi6EE5enterEh
// family 0x02d7220 _ZN3per12TableMachineINS_9MachinistILi17EEELi17EE5enterEh
// family 0x01ed900 _ZN3per12TableMachineINS_9MachinistILi15EEELi15EE5leaveEh
// family 0x047dd40 _ZN3per12TableMachineINS_9MachinistILi7EEELi7EE5enterEh
// family 0x0259f10 _ZN3per12TableMachineINS_9MachinistILi5EEELi5EE5leaveEh
// family 0x01ee360 _ZN3per12TableMachineINS_9MachinistILi15EEELi15EE3runEv
// family 0x00647b0 _ZNK3per12TableMachineINS_9MachinistILi2EEELi2EE6nameOfEi
// family 0x087f1b0 _ZN3per12TableMachineINS_7ChangerILi6EEELi6EE6changeEh
// family 0x025ef20 _ZN3per12TableMachineINS_9MachinistILi5EEELi5EE3runEv
// family 0x0088600 _ZNK3per12TableMachineINS_9MachinistILi5EEELi5EE6nameOfEi
// family 0x026c090 _ZN3per12TableMachineINS_9MachinistILi13EEELi13EE5leaveEh
// family 0x01e9b90 _ZNK3per12TableMachineINS_9MachinistILi15EEELi15EE6nameOfEi
// family 0x018dd10 _ZN3per12TableMachineINS_9MachinistILi16EEELi16EE5enterEh
// family 0x0f506a0 _ZN3per12TableMachineINS_7ChangerILi4EEELi4EE6changeEh
// family 0x082da10 _ZN3per12TableMachineINS_9MachinistILi6EEELi6EE5leaveEh
// family 0x02d7180 _ZN3per12TableMachineINS_9MachinistILi17EEELi17EE5leaveEh
// family 0x026d570 _ZN3per12TableMachineINS_9MachinistILi13EEELi13EE3runEv
// family 0x047dca0 _ZN3per12TableMachineINS_9MachinistILi7EEELi7EE5leaveEh
// family 0x09b5630 _ZNK3per12TableMachineINS_9MachinistILi6EEELi6EE6nameOfEi
// family 0x09b6c60 _ZN3per12TableMachineINS_9MachinistILi6EEELi6EE3runEv
// family 0x02dc520 _ZN3per12TableMachineINS_9MachinistILi17EEELi17EE3runEv
// family 0x0491070 _ZN3per12TableMachineINS_9MachinistILi7EEELi7EE3runEv
// family 0x0a29c40 _ZN3per12TableMachineINS_7ChangerILi2EEELi2EE6changeEh
// family 0x0591260 _ZN3per12TableMachineINS_9MachinistILi8EEELi8EE5enterEh
// family 0x05c32a0 _ZN3per12TableMachineINS_9MachinistILi9EEELi9EE5enterEh
// family 0x02bca40 _ZN3per12TableMachineINS_9MachinistILi11EEELi11EE5enterEh
// family 0x01e2100 _ZN3per12TableMachineINS_9MachinistILi14EEELi14EE5enterEh
// family 0x02cafa0 _ZNK3per12TableMachineINS_9MachinistILi17EEELi17EE6nameOfEi
// family 0x018dc70 _ZN3per12TableMachineINS_9MachinistILi16EEELi16EE5leaveEh
// family 0x01e2980 _ZN3per12TableMachineINS_9MachinistILi14EEELi14EE3runEv
// family 0x0267e90 _ZNK3per12TableMachineINS_9MachinistILi13EEELi13EE6nameOfEi
// family 0x018e700 _ZN3per12TableMachineINS_9MachinistILi16EEELi16EE3runEv
// family 0x0160920 _ZN3per12TableMachineINS_9MachinistILi12EEELi12EE5enterEh
// family 0x0459a00 _ZN3per12TableMachineINS_9MachinistILi18EEELi18EE5enterEh
// family 0x027f0d0 _ZN3per12TableMachineINS_9MachinistILi19EEELi19EE5enterEh
// family 0x0300f20 _ZN3per12TableMachineINS_9MachinistILi20EEELi20EE5enterEh
// family 0x0490290 _ZNK3per12TableMachineINS_9MachinistILi7EEELi7EE6nameOfEi
// family 0x018c320 _ZNK3per12TableMachineINS_9MachinistILi16EEELi16EE6nameOfEi
// family 0x07c4500 _ZN3per12TableMachineINS_7ChangerILi5EEELi5EE6changeEh
// family 0x05911c0 _ZN3per12TableMachineINS_9MachinistILi8EEELi8EE5leaveEh
// family 0x05c3200 _ZN3per12TableMachineINS_9MachinistILi9EEELi9EE5leaveEh
// family 0x02bc9a0 _ZN3per12TableMachineINS_9MachinistILi11EEELi11EE5leaveEh
// family 0x01e2060 _ZN3per12TableMachineINS_9MachinistILi14EEELi14EE5leaveEh
// family 0x05918d0 _ZN3per12TableMachineINS_9MachinistILi8EEELi8EE3runEv
// family 0x05c3c20 _ZN3per12TableMachineINS_9MachinistILi9EEELi9EE3runEv
// family 0x02be020 _ZN3per12TableMachineINS_9MachinistILi11EEELi11EE3runEv
// family 0x01dd850 _ZNK3per12TableMachineINS_9MachinistILi14EEELi14EE6nameOfEi
// family 0x01a53b0 _ZNK3per12TableMachineINS_9MachinistILi19EEELi19EE6nameOfEi
// family 0x02fb870 _ZNK3per12TableMachineINS_9MachinistILi20EEELi20EE6nameOfEi
// family 0x0160880 _ZN3per12TableMachineINS_9MachinistILi12EEELi12EE5leaveEh
// family 0x0459960 _ZN3per12TableMachineINS_9MachinistILi18EEELi18EE5leaveEh
// family 0x027f030 _ZN3per12TableMachineINS_9MachinistILi19EEELi19EE5leaveEh
// family 0x0300e80 _ZN3per12TableMachineINS_9MachinistILi20EEELi20EE5leaveEh
// family 0x058e900 _ZNK3per12TableMachineINS_9MachinistILi8EEELi8EE6nameOfEi
// family 0x01d4140 _ZNK3per12TableMachineINS_9MachinistILi11EEELi11EE6nameOfEi
// family 0x034cad0 _ZNK3per12TableMachineINS_9MachinistILi18EEELi18EE6nameOfEi
// family 0x01620c0 _ZN3per12TableMachineINS_9MachinistILi12EEELi12EE3runEv
// family 0x045a2f0 _ZN3per12TableMachineINS_9MachinistILi18EEELi18EE3runEv
// family 0x027f9f0 _ZN3per12TableMachineINS_9MachinistILi19EEELi19EE3runEv
// family 0x03020d0 _ZN3per12TableMachineINS_9MachinistILi20EEELi20EE3runEv
// family 0x015f2b0 _ZNK3per12TableMachineINS_9MachinistILi12EEELi12EE6nameOfEi
// family 0x04302b0 _ZN3per12TableMachineINS_9MachinistILi10EEELi10EE5enterEh
// family 0x06a88e0 _ZN3per12TableMachineINS_9MachinistILi21EEELi21EE5enterEh
// family 0x01fc1a0 _ZN3per12TableMachineINS_9MachinistILi27EEELi27EE5enterEh
// family 0x05c1380 _ZNK3per12TableMachineINS_9MachinistILi9EEELi9EE6nameOfEi
// family 0x0f4dc40 _ZN3per12TableMachineINS_7ChangerILi3EEELi3EE6changeEh
// family 0x0a0f9f0 _ZN3per12TableMachineINS_7ChangerILi8EEELi8EE6changeEh
// family 0x09d0590 _ZN3per12TableMachineINS_7ChangerILi13EEELi13EE6changeEh
// family 0x0250bd0 _ZN3per12TableMachineINS_7ChangerILi19EEELi19EE6changeEh
// family 0x0430210 _ZN3per12TableMachineINS_9MachinistILi10EEELi10EE5leaveEh
// family 0x06a8840 _ZN3per12TableMachineINS_9MachinistILi21EEELi21EE5leaveEh
// family 0x01fc100 _ZN3per12TableMachineINS_9MachinistILi27EEELi27EE5leaveEh
// family 0x0431760 _ZN3per12TableMachineINS_9MachinistILi10EEELi10EE3runEv
// family 0x06a8f80 _ZN3per12TableMachineINS_9MachinistILi21EEELi21EE3runEv
// family 0x01fcaf0 _ZN3per12TableMachineINS_9MachinistILi27EEELi27EE3runEv
// family 0x06bbb50 _ZN3per12TableMachineINS_9MachinistILi23EEELi23EE5enterEh
// family 0x0442400 _ZN3per12TableMachineINS_9MachinistILi24EEELi24EE5enterEh
// family 0x03bfd40 _ZN3per12TableMachineINS_9MachinistILi25EEELi25EE5enterEh
// family 0x091f520 _ZN3per12TableMachineINS_9MachinistILi26EEELi26EE5enterEh
// family 0x0212860 _ZN3per12TableMachineINS_9MachinistILi28EEELi28EE5enterEh
// family 0x0efa2b0 _ZN3per12TableMachineINS_9MachinistILi43EEELi43EE5enterEh
// family 0x042c6d0 _ZNK3per12TableMachineINS_9MachinistILi10EEELi10EE6nameOfEi
// family 0x06a5f70 _ZNK3per12TableMachineINS_9MachinistILi21EEELi21EE6nameOfEi
// family 0x01f8360 _ZNK3per12TableMachineINS_9MachinistILi27EEELi27EE6nameOfEi
// family 0x06bbab0 _ZN3per12TableMachineINS_9MachinistILi23EEELi23EE5leaveEh
// family 0x0442360 _ZN3per12TableMachineINS_9MachinistILi24EEELi24EE5leaveEh
// family 0x03bfca0 _ZN3per12TableMachineINS_9MachinistILi25EEELi25EE5leaveEh
// family 0x091f480 _ZN3per12TableMachineINS_9MachinistILi26EEELi26EE5leaveEh
// family 0x02127c0 _ZN3per12TableMachineINS_9MachinistILi28EEELi28EE5leaveEh
// family 0x0efa210 _ZN3per12TableMachineINS_9MachinistILi43EEELi43EE5leaveEh
// family 0x06bc3b0 _ZN3per12TableMachineINS_9MachinistILi23EEELi23EE3runEv
// family 0x0442ab0 _ZN3per12TableMachineINS_9MachinistILi24EEELi24EE3runEv
// family 0x03c11a0 _ZN3per12TableMachineINS_9MachinistILi25EEELi25EE3runEv
// family 0x0213bc0 _ZN3per12TableMachineINS_9MachinistILi28EEELi28EE3runEv
// family 0x0efa190 _ZN3per12TableMachineINS_9MachinistILi43EEELi43EE3runEv
// family 0x0da08c0 _ZNK3per12TableMachineINS_9MachinistILi1EEELi1EE6nameOfEi
// family 0x06b92d0 _ZNK3per12TableMachineINS_9MachinistILi23EEELi23EE6nameOfEi
// family 0x04409c0 _ZNK3per12TableMachineINS_9MachinistILi24EEELi24EE6nameOfEi
// family 0x03bbf50 _ZNK3per12TableMachineINS_9MachinistILi25EEELi25EE6nameOfEi
// family 0x091f070 _ZNK3per12TableMachineINS_9MachinistILi26EEELi26EE6nameOfEi
// family 0x0211400 _ZNK3per12TableMachineINS_9MachinistILi28EEELi28EE6nameOfEi
// family 0x0e5e720 _ZNK3per12TableMachineINS_9MachinistILi39EEELi39EE6nameOfEi
// family 0x0ef8e50 _ZNK3per12TableMachineINS_9MachinistILi43EEELi43EE6nameOfEi
