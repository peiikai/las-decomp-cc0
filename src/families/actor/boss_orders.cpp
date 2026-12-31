// What the callbacks of a boss tell it once it is still there: to start its event, or to go into a state. The class names are
// guesses, the names of the events are the game's.
// build: lto
#include "actor/std.h"
#include "actor/Factory.h"
#include "lib/actor.h"
#include "lib/states.h"

namespace per {
struct Event { void playNamed(const Name& name, int mode); };            // actor/EventStep.h
struct StateMachine { void change(unsigned char state) noexcept; };      // lib/actor_small.cpp
struct Boss : Object {
    template <class T, int AT> T& at() { return *(T*)((char*)this + AT); }
};
struct BossCallback {
    std::weak_ptr<Boss> mBoss;
#define START(NAME, AT) __attribute__((used)) void start##NAME() const { \
        auto boss = mBoss.lock(); \
        if (isAlive(boss)) boss->at<Event*, AT>()->playNamed(Name(#NAME "Start", sizeof(#NAME "Start") - 1), 0); \
    }
    START(BossBlob, 0x1800) START(DeguArmos, 0x1768) START(HiploopHover, 0x1778)
    START(MightPunch, 0x1470) START(Rola, 0x1670) START(StoneHinox, 0x1648)
    template <int AT, int STATE> __attribute__((used)) void setState() const {
        auto boss = mBoss.lock();
        if (isAlive(boss)) boss->at<StateMachine, AT>().change(STATE);
    }
};
template void BossCallback::setState<0xff0, 15>() const;
template void BossCallback::setState<0xff0, 1>() const;
template void BossCallback::setState<0xff0, 2>() const;
template void BossCallback::setState<0x2b0, 1>() const;
}
// family 0x0213470 _ZNK3per12BossCallback13startBossBlobEv
// family 0x026cd80 _ZNK3per12BossCallback14startDeguArmosEv
// family 0x03e6690 _ZNK3per12BossCallback17startHiploopHoverEv
// family 0x04ed8c0 _ZNK3per12BossCallback15startMightPunchEv
// family 0x06200d0 _ZNK3per12BossCallback9startRolaEv
// family 0x06d5f10 _ZNK3per12BossCallback15startStoneHinoxEv
// family 0x021f220 _ZNK3per12BossCallback8setStateILi4080ELi15EEEvv
// family 0x0270df0 _ZNK3per12BossCallback8setStateILi4080ELi1EEEvv
// family 0x06d9f80 _ZNK3per12BossCallback8setStateILi4080ELi2EEEvv
// family 0x0bb4c50 _ZNK3per12BossCallback8setStateILi688ELi1EEEvv
