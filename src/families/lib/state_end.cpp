// build: lto types.cpp
// The ways a state of an enemy ends. Every enemy class calls these from its own copies of the state code (states.cpp).
// Names are guesses.
#include "lib/actor.h"
#include "lib/states.h"
#include <array>

#define KEEP __attribute__((used))

static const std::array<unsigned short, 16> cUpTo = {{0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff, 0x7ff, 0xfff,
                                                      0x1fff, 0x3fff, 0x7fff, 0xffff}};

// 0x7cfcf0: the current step and the ones below it are done.
KEEP void finishStep(Context& context) {
    auto actor = find<Actor>(context);
    if (isAlive(actor)) actor->mSteps &= ~cUpTo.at(actor->mStep);
}

// 0x7d0120: back to the first step when none is left.
KEEP void finishIfDone(Context& context) {
    auto actor = find<Actor>(context);
    if (isAlive(actor)) if (!actor->mSteps) actor->mStep = 0;
}

// 0x7cff10: tell the actor, then forget all steps.
KEEP void finishAll(Context& context) {
    auto actor = find<Actor>(context);
    if (isAlive(actor)) actor->leaveState();
}

// 0xfa99f0
std::shared_ptr<Object> Context::findFirst(std::function<bool(const std::shared_ptr<Object>&)> filter) {
    std::shared_ptr<Object> found;
    forEach([filter, &found](const std::shared_ptr<Object>& o) {
        if (!filter(o)) return true;
        found = o;
        return false;
    });
    return found;
}
KEEP void useFind(Context& c, std::shared_ptr<Object>& o) { o = c.findFirst([](const std::shared_ptr<Object>&) { return true; }); }

// Matched against the game (one address of each family):
// family 0x0029bf0 _ZNSt3__110__function6__funcIZ4findI5ActorENS_10shared_ptrIT_EER7ContextNS_8functionIFbRKS6_EEEEUlRKNS4_I6ObjectEEE_NS_9allocatorISI_EEFbSH_EEclESH_
// family 0x00102c0 _ZNKSt3__110__function6__funcIZ4findI5ActorENS_10shared_ptrIT_EER7ContextNS_8functionIFbRKS6_EEEEUlRKNS4_I6ObjectEEE_NS_9allocatorISI_EEFbSH_EE7__cloneEv
// family 0x00296f0 _Z4findI5ActorENSt3__110shared_ptrIT_EER7ContextNS1_8functionIFbRKS4_EEE
// family 0x07cfcf0 _Z10finishStepR7Context
// family 0x07cff10 _Z9finishAllR7Context
// family 0x0fa99f0 _ZN7Context9findFirstENSt3__18functionIFbRKNS0_10shared_ptrI6ObjectEEEEE
// family 0x00086d0 _ZNSt3__117bad_function_callD0Ev
// family 0x07d0120 _Z12finishIfDoneR7Context
// family 0x0fa9ca0 _ZNKSt3__110__function6__funcIZN7Context9findFirstENS_8functionIFbRKNS_10shared_ptrI6ObjectEEEEEE3$_0NS_9allocatorISB_EES9_E7__cloneEv
// family 0x0fa9d40 _ZNKSt3__110__function6__funcIZN7Context9findFirstENS_8functionIFbRKNS_10shared_ptrI6ObjectEEEEEE3$_0NS_9allocatorISB_EES9_E7__cloneEPNS0_6__baseIS9_EE
