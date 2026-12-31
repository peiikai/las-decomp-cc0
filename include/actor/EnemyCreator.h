// The enemy classes with one creator: their base class with its ten states is built inside the creator too.
#pragma once
#include "actor/Creator.h"
#define ENEMY_BASE per::Resident<0x2b0>
#define ENEMY_ARG per::LevelArg
#include "actor/EnemyStates.h"

// Kept in one SIMD register like Vector3f.
namespace nn { namespace util { struct Quaternion { Vector3f::Lanes mValue; __attribute__((visibility("default"))) static const Quaternion ConstantIdentity; }; } }

inline per::Enemy::Enemy(const per::LevelArg& arg) : per::Resident<0x2b0>(arg) {}
static_assert(sizeof(per::Enemy) == 0xff0, "");

namespace per {
// Five steps: its names are the same class as those of CarryWork in every enemy, so both use one table (0x1b55ee0).
template <> struct StepsPart<5> : StepsHead {
    StepsPart() : mNames(0) {}
    ~StepsPart() override;
    struct Step { void (StepsPart::*enter)(); void (StepsPart::*update)(); void (StepsPart::*leave)(); };
    void* mOwner = nullptr;                                     // 0x40
    Step mSteps[5];                                             // 0x48
    StepNames mNames;
};
// Seen behind the five steps in three classes; the order of the stores comes from its constructor. Meaning not known.
struct TailPart { TailPart() { mC = 0; mB = 0; mA = 0; } long mA; char mB; int : 0; char mC; };
// Sets its flags before the members of the class on top.
template <int Kinds, int Traits> struct EnemyWith : Enemy {
    EnemyWith(const LevelArg& arg) : Enemy(arg) { mKinds |= Kinds; mTraits |= Traits; }
    ~EnemyWith() override;
};
}
