// The settings of the reaction states written by hand in the set-up of an enemy (instead of actor/EnemyLoadHere.h, which reads them from a file): the BomberGreen.
// Everything here is a guess but the offsets and the order.
#pragma once
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct BraceSetup : BodySetup {                                     // vtable 0x1b51758: no motion of its own
    BraceSetup() {}
    BraceSetup(std::shared_ptr<Clips> clips) : BodySetup(clips, nullptr) {}
};
struct HitSetup : BodySetup {                                       // vtable 0x1b517b8, as DamageSetup of actor/EnemySetUp.h, with one motion
    HitSetup() {}
    HitSetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) : BodySetup(clips, motion) {}
};
// Made by a function of its own that the linker puts in.
__attribute__((weak)) void setKind(BodySetup& setup, unsigned char kind) { setup.mKind = kind; }
template <class T> __attribute__((weak)) T clipSetup(const std::shared_ptr<Clips>& clips) { T setup(clips); setKind(setup, 2); return setup; }
struct FallSetup {                                                  // of the states 0xa00 and 0xa30
    FallSetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) : mClips(clips), mMotion(motion) {}
    std::shared_ptr<Clips> mClips;
    std::shared_ptr<Motion> mMotion;
};
struct FallState { std::shared_ptr<Clips> mClips; std::shared_ptr<Motion> mMotion; __attribute__((weak)) void setUp(const FallSetup& s) { mClips = s.mClips; mMotion = s.mMotion; } };
struct CarrySetup {
    CarrySetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) : mClips(clips), mMotion(motion) {}
    std::shared_ptr<Clips> mClips;
    std::shared_ptr<Motion> mMotion;
    int _20 = 0x1000000; bool _24 = true;
};
struct ThrowEffect; struct ThrowSound;
struct ThrowSetup {
    ThrowSetup(std::shared_ptr<Clips> clips, std::shared_ptr<Motion> motion) : mClips(clips), mMotion(motion) {}
    std::shared_ptr<Clips> mClips;
    std::shared_ptr<Motion> mMotion;
    std::shared_ptr<ThrowEffect> _20;
    float _30 = 0;
    std::shared_ptr<ThrowSound> _38;
};
struct CarryState { void setUp(NOESCAPE const CarrySetup& setup); void finish() noexcept; void setKind(unsigned char kind) { at<unsigned char>(this, 0x306) = kind; finish(); } };   // 0x07d1130, 0x07d5860
struct ThrowState { void setUp(NOESCAPE const ThrowSetup& setup) noexcept; };                               // 0x07cac10
#define STATE_OF(TYPE, AT) at<TYPE>(this, AT)
#define SET_BODY(TYPE, AT, ...) { TYPE setup(__VA_ARGS__); setup.mKind = 2; STATE_OF(BodyState, AT).setUp(setup); }
}
}
