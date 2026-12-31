// build: lto types.cpp
// What the state code of an enemy asks about its actor. Names are guesses.
#include "lib/actor.h"
#include "lib/states.h"

#define KEEP __attribute__((used))

// The same as find, for code that only uses the part with the steps.
std::shared_ptr<Stepper> findStepper(Context& context, std::function<bool(const std::shared_ptr<Stepper>&)> filter) {
    return find<Actor>(context, [filter](const std::shared_ptr<Actor>& actor) { return filter(actor); });
}
inline std::shared_ptr<Stepper> findStepper(Context& context) {
    return findStepper(context, [](const std::shared_ptr<Stepper>&) { return true; });
}

// The arguments of a condition: the value to compare and what it is compared with.
struct Compared { char _0[0xd]; unsigned char mKind; };
struct Conditions { char _0[0x20]; const Compared* mCompared; const void* mValues; };
struct Answer { unsigned char mResult, mDetail; };                 // 3: there is no actor
Answer compareValue(unsigned char kind, const void* values) noexcept;       // 0x0b3d40

KEEP Answer askActor(Context& context, const void*, const Conditions& conditions) {
    auto actor = find<Actor>(context);
    if (!isAlive(actor)) return {3, 0};
    return compareValue(conditions.mCompared->mKind, conditions.mValues);
}

// The group of a boss, which counts its rounds.
struct BossContext : Context { char _0[0xbed]; unsigned char mRounds; };
KEEP bool isStepOver(BossContext& context) {
    auto actor = findStepper(context);
    if (!isAlive(actor)) return false;
    if (actor->mStep == 5) return context.mRounds == 3;
    return actor->mStep == 0;
}
KEEP bool hasActor(Context& context) { return findStepper(context, [](const std::shared_ptr<Stepper>& a) { return a->mStep == 1; }) != nullptr; }
KEEP void useFind(Context& c, std::shared_ptr<Actor>& o) { o = find<Actor>(c); }

// Matched against the game (one address of each family):
// family 0x024c390 _Z8askActorR7ContextPKvRK10Conditions
// family 0x024c010 _Z10isStepOverR11BossContext
// family 0x015c200 _Z11findStepperR7ContextNSt3__18functionIFbRKNS1_10shared_ptrI7StepperEEEEE
// family 0x015c5e0 _ZNSt3__110__function6__funcIZ11findStepperR7ContextNS_8functionIFbRKNS_10shared_ptrI7StepperEEEEEE3$_0NS_9allocatorISC_EEFbRKNS5_I5ActorEEEEclESI_
