// The step of an actor that keeps its states in a table: what the list of all objects calls (ObjectList::add). Names are guesses.
// build: lto
#include "lib/actor.h"
#include "actor/StateTable.h"

namespace per {
template <int AT, int N> struct Stated : Object {
    struct Owner { void* _0; };
    char _44[AT - 0x44];
    TableMachine<Owner, N> mStates;                                      // AT
    void update() {
        if (mStates.mState == 0xff) mStates.change(0);
        mStates.run();
        mStates.mFrames++;
    }
};
template <class T> struct Update {                                       // a lambda in the game, behind the vtable of its std::function
    void* _0;
    std::shared_ptr<T> mObject;
    KEEP JobPtr operator()() const { if (mObject->canUpdate()) mObject->update(); return JobPtr(); }
};
template struct Update<Stated<0x300, 5>>;
template struct Update<Stated<0x2b0, 3>>;
template struct Update<Stated<0x2e0, 2>>;
template struct Update<Stated<0x2f0, 2>>;
template struct Update<Stated<0x2b0, 4>>;
template struct Update<Stated<0x2f0, 3>>;
}
// family 0x008aa20 _ZNK3per6UpdateINS_6StatedILi768ELi5EEEEclEv
// family 0x0a69c00 _ZNK3per6UpdateINS_6StatedILi688ELi3EEEEclEv
// family 0x0aaa040 _ZNK3per6UpdateINS_6StatedILi736ELi2EEEEclEv
// family 0x0b05340 _ZNK3per6UpdateINS_6StatedILi752ELi2EEEEclEv
// family 0x0c7e990 _ZNK3per6UpdateINS_6StatedILi688ELi4EEEEclEv
// family 0x0cbc5c0 _ZNK3per6UpdateINS_6StatedILi752ELi3EEEEclEv
