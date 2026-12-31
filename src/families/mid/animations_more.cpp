// Like animations.cpp, with more components: one that moves the materials (0x1769b0 makes it) and one that colours the actor when it is hit (0x1771b0).
// Names are guesses; the texts are from the game.
// build: lto
// level: O3
#include "actor/HitColor.h"

namespace per {
struct Tackler : Animated<0x1670, 0x1680> { void makeClips(); std::shared_ptr<MotionClip<2>> mClips[2]; std::shared_ptr<MaterialAnimation> mMaterials; std::shared_ptr<HitColor> mHitColor; };
static const char* const cTacklerClips[] = {"wait_move", "tackle_sign"};
// family 0x0777ce0 _ZN3per7Tackler9makeClipsEv
__attribute__((used)) void Tackler::makeClips() {
    mAnimation = makeAnimation(this, NAME("SkeletalAnimationComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 2; i++) mClips[i] = makeClip<2>(findClip(mArchive, cTacklerClips[i]), bones);
    mMaterials = makeMaterialAnimation(this, NAME("MaterialAnimationComp"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColorComp"), mMaterials);
}
struct Shooter : Animated<0x1820, 0x1830> { void makeClips(); std::shared_ptr<MotionClip<1>> mClips[6]; std::shared_ptr<MaterialAnimation> mMaterials; std::shared_ptr<HitColor> mHitColor; };
static const char* const cShooterClips[] = {"wait_move", "run", "shot", "tackle", "tackle_st", "tackle_sign"};
// family 0x0765990 _ZN3per7Shooter9makeClipsEv
__attribute__((used)) void Shooter::makeClips() {
    mAnimation = makeAnimation(this, NAME("SkeletalAnimationComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 6; i++) mClips[i] = makeClip<1>(findClip(mArchive, cShooterClips[i]), bones);
    mMaterials = makeMaterialAnimation(this, NAME("MaterialAnimationComp"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColorComp"), mMaterials);
}
struct Popper : Animated<0x15e0, 0x15f0> { void makeClips(); std::shared_ptr<MotionClip<1>> mClips[12]; std::shared_ptr<MaterialAnimation> mMaterials; std::shared_ptr<HitColor> mHitColor; };
static const char* const cPopperClips[] = {"wait", "weak_wait", "damage", "pop_st", "pop_lp", "pop_ed", "pop_feint", "depop", "attack_st", "demo_pop", "dead", "laugh"};
// family 0x04d3570 _ZN3per6Popper9makeClipsEv
__attribute__((used)) void Popper::makeClips() {
    mAnimation = makeAnimation(this, NAME("SkeletalAnimationComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 12; i++) mClips[i] = makeClip<1>(findClip(mArchive, cPopperClips[i]), bones);
    mMaterials = makeMaterialAnimation(this, NAME("MaterialAnimationComp"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColorComp"), mMaterials);
}
struct Zombie : Animated<0x1000, 0x1010> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mClips[5]; };
static const char* const cZombieClips[] = {"depop", "hide_wait", "pop", "wait", "walk"};
// family 0x07a5040 _ZN3per6Zombie9makeClipsEv
__attribute__((used)) void Zombie::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Zombie:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 5; i++) mClips[i] = makeClip<2>(findClip(mArchive, cZombieClips[i]), bones);
}
}
