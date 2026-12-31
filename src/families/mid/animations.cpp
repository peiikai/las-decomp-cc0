// An actor makes the component that moves its skeleton and one clip for each movement it knows.
// Names are guesses; the texts are from the game.
// build: lto
// level: O3
#include "actor/SkeletonClips.h"

namespace per {
struct PukuPuku : Animated<0x1008, 0x1018> { void makeClips() noexcept; std::shared_ptr<MotionClip<1>> mClips[8]; };
static const char* const cPukuPukuClips[] = {"contact", "jump_ed", "jump_lp", "jump_lp_re", "jump_st", "stun", "wait", "walk"};
// family 0x0610010 _ZN3per8PukuPuku9makeClipsEv
__attribute__((used)) void PukuPuku::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("PukuPuku:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 8; i++) mClips[i] = makeClip<1>(findClip(mArchive, cPukuPukuClips[i]), bones);
}
struct Albatoss : Animated<0x1000, 0x1030> { void makeClips() noexcept; std::shared_ptr<MotionClip<1>> mClips[16]; };
static const char* const cAlbatossClips[] = {"attack_claw", "attack_claw_ed", "attack_claw_lp", "attack_claw_st", "attack_flapping", "attack_flapping_ed", "attack_flapping_st", "damage_hovering", "damage_rush", "hovering_lp", "hovering_lp_fast", "hovering_st", "piccolo_wait", "rush", "rush_return", "rush_st"};
// family 0x0164f10 _ZN3per8Albatoss9makeClipsEv
__attribute__((used)) void Albatoss::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Albatoss:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 16; i++) mClips[i] = makeClip<1>(findClip(mArchive, cAlbatossClips[i]), bones);
}
struct Angler : Animated<0x1000, 0x1020> { void makeClips() noexcept; std::shared_ptr<MotionClip<1>> mClips[11]; };
static const char* const cAnglerClips[] = {"damage", "down", "down_damage", "down_ed", "down_st", "roar", "tackle", "tackle_ed", "tackle_sign", "turn_180", "wait_move"};
// family 0x0191420 _ZN3per6Angler9makeClipsEv
__attribute__((used)) void Angler::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Angler:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 11; i++) mClips[i] = makeClip<1>(findClip(mArchive, cAnglerClips[i]), bones);
}
struct Dodongo : Animated<0x1000, 0x1058> { void makeClips() noexcept; std::shared_ptr<MotionClip<1>> mClips[12]; };
static const char* const cDodongoClips[] = {"close_move", "close_turn_l", "close_turn_r", "damage", "dead", "eat", "move", "not_eat", "close_turn_180", "turn_l", "turn_r", "close_wait"};
// family 0x031c840 _ZN3per7Dodongo9makeClipsEv
__attribute__((used)) void Dodongo::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Dodongo:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 12; i++) mClips[i] = makeClip<1>(findClip(mArchive, cDodongoClips[i]), bones);
}
struct PotDemonPot : Animated<0x1000, 0x1010> { void makeClips() noexcept; std::shared_ptr<MotionClip<1>> mClips[13]; };
static const char* const cPotDemonPotClips[] = {"appear", "attack_fire", "attack_juggling", "bound", "demo_pop", "getup", "pot_depop", "pot_pop", "pot_wait", "stun", "stun_wait", "wait", "walk"};
// family 0x05ffef0 _ZN3per11PotDemonPot9makeClipsEv
__attribute__((used)) void PotDemonPot::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("DemonPot:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 13; i++) mClips[i] = makeClip<1>(findClip(mArchive, cPotDemonPotClips[i]), bones);
}
struct FishingRod : Animated<0x2a8, 0x2b8> { void makeClips() noexcept; std::shared_ptr<MotionClip<1>> mClips[18]; };
static const char* const cFishingRodClips[] = {"idle_pole", "pole_casting_lp", "lure_throw_st", "lure_throw_lp", "lure_throw_ed", "idle_casting", "casting_reel", "casting_reel_fast", "pole_pull_u", "hit_success", "hit_fail", "idle_fishing", "hit_reel", "hit_reel_strong", "fish_hang_st", "fish_hang_lp", "fish_lost", "pole_return"};
// family 0x0b7e8f0 _ZN3per10FishingRod9makeClipsEv
__attribute__((used)) void FishingRod::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("FishingRod:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 18; i++) mClips[i] = makeClip<1>(findClip(mArchive, cFishingRodClips[i]), bones);
}
struct PanelFallMaster : Animated<0x14c0, 0x14d0> { void makeClips(); char _gap[0xb0]; std::shared_ptr<MotionClip<1>> mClips[10]; };
static const char* const cPanelFallMasterClips[] = {"fly_pop", "fly_wait", "fly_return", "fly_attack_sign", "fly_attack_st", "fly_attack", "wait", "attack_cancel", "damage", "dead"};
// family 0x0cf4010 _ZN3per15PanelFallMaster9makeClipsEv
__attribute__((used)) void PanelFallMaster::makeClips() {
    mAnimation = makeAnimation(this, NAME("PanelFallMaster:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 10; i++) mClips[i] = makeClip<1>(findClip(mArchive, cPanelFallMasterClips[i]), bones);
}
struct BoxDoor : Animated<0x428, 0x438> { void makeClips(); std::shared_ptr<MotionClip<1>> mClips[6]; };
static const char* const cBoxDoorClips[] = {"open_st_st", "open_st_lp", "open_st_ed", "open_wait", "close", "close_wait"};
// family 0x0c0e940 _ZN3per7BoxDoor9makeClipsEv
__attribute__((used)) void BoxDoor::makeClips() {
    mAnimation = makeAnimation(this, NAME("SkeletalAnimationComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 6; i++) mClips[i] = makeClip<1>(findClip(mArchive, cBoxDoorClips[i]), bones);
}
struct CraneGameButton : Animated<0x2a8, 0x2b8> { void makeClips(); std::shared_ptr<MotionClip<1>> mClips[12]; };
static const char* const cCraneGameButtonClips[] = {"CraneGameButtonA_On", "CraneGameButtonA_OnLoop", "CraneGameButtonA_Off", "CraneGameButtonA_OffLoop", "CraneGameButtonX_On", "CraneGameButtonX_OnLoop", "CraneGameButtonX_Off", "CraneGameButtonX_OffLoop", "CraneGameButtonAX_On", "CraneGameButtonAX_OnLoop", "CraneGameButtonAX_Off", "CraneGameButtonAX_OffLoop"};
// family 0x0ae6e30 _ZN3per15CraneGameButton9makeClipsEv
__attribute__((used)) void CraneGameButton::makeClips() {
    if (!mModel) return;
    mAnimation = makeAnimation(this, NAME("SkeletalAnim"), mModel);
    for (size_t i = 0; i < 12; i++) mClips[i] = makeClip<1>(findClip(mArchive, cCraneGameButtonClips[i]), mAnimation->bones());
}
struct FisheryFish : Animated<0x2f8, 0x308> { void makeClips() noexcept; std::shared_ptr<MotionClip<1>> mClips[14]; unsigned short kind() const { return *(const unsigned short*)((const char*)this + 0xa0); } };
static const char* const cFisheryFishClips[] = {"wait", "swim_wandering", "swim_catching", "swim_angry", "turn", "catching", "poke", "poke_wait", "get", "get_lp", "jump_st", "jump_lp", "jump_lp_re", "jump_ed"};
// family 0x0b5eeb0 _ZN3per11FisheryFish9makeClipsEv
__attribute__((used)) void FisheryFish::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("FisheryFish:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    unsigned char count = kind() == 0x22c ? 14 : 10;
    for (unsigned char i = 0; i < count; i++) mClips[i] = makeClip<1>(findClip(mArchive, cFisheryFishClips[i]), bones);
}
struct AnglerBlock : Animated<0x2a8, 0x2c8> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mFall; unsigned char mKind; };
static const char* const cAnglerBlockClips[] = {"fall_01", "fall_02", "fall_03"};
// family 0x0a65770 _ZN3per11AnglerBlock9makeClipsEv
__attribute__((used)) void AnglerBlock::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("AnglerBlock:SklAnimComp"), mModel);
    mFall = makeClip<2>(findClip(mArchive, cAnglerBlockClips[mKind]), mAnimation->bones());
}
struct GiantBubble : Animated<0x1000, 0x1010> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mClips[1]; };
static const char* const cGiantBubbleClips[] = {"wait_move"};
// family 0x0372130 _ZN3per11GiantBubble9makeClipsEv
__attribute__((used)) void GiantBubble::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("GiantBubble:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 1; i++) mClips[i] = makeClip<2>(findClip(mArchive, cGiantBubbleClips[i]), bones);
}
struct FishingBoat : Animated<0x2a8, 0x2d0> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mWait; };
// family 0x0b6aff0 _ZN3per11FishingBoat9makeClipsEv
__attribute__((used)) void FishingBoat::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("FishingBoat:SklAnimComp"), mModel);
    mWait = makeClip<2>(findClip(mArchive, "wait"), mAnimation->bones());
}
struct Gesso : Animated<0x1000, 0x1010> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mClips[2]; };
static const char* const cGessoClips[] = {"wait", "walk"};
// family 0x035a6e0 _ZN3per5Gesso9makeClipsEv
__attribute__((used)) void Gesso::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Gesso:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 2; i++) mClips[i] = makeClip<2>(findClip(mArchive, cGessoClips[i]), bones);
}
struct Minigler : Animated<0x1000, 0x1010> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mClips[2]; };
static const char* const cMiniglerClips[] = {"turn_180", "walk"};
// family 0x0509f20 _ZN3per8Minigler9makeClipsEv
__attribute__((used)) void Minigler::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Minigler:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 2; i++) mClips[i] = makeClip<2>(findClip(mArchive, cMiniglerClips[i]), bones);
}
struct Pakkun : Animated<0x1010, 0x1060> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mClips[4]; };
static const char* const cPakkunClips[] = {"depop", "lower_wait", "pop", "upper_wait"};
// family 0x055fb90 _ZN3per6Pakkun9makeClipsEv
__attribute__((used)) void Pakkun::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Pakkun:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 4; i++) mClips[i] = makeClip<2>(findClip(mArchive, cPakkunClips[i]), bones);
}
struct Hiploop : Animated<0x1000, 0x1010> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mClips[4]; };
static const char* const cHiploopClips[] = {"remove_mask", "wait", "walk", "walk_off"};
// family 0x03d56d0 _ZN3per7Hiploop9makeClipsEv
__attribute__((used)) void Hiploop::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Hiploop:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 4; i++) mClips[i] = makeClip<2>(findClip(mArchive, cHiploopClips[i]), bones);
}
struct Kuribo : Animated<0x1000, 0x1020> { void makeClips() noexcept; std::shared_ptr<MotionClip<2>> mClips[4]; };
static const char* const cKuriboClips[] = {"treaded", "wait", "walk", "walk_shake"};
// family 0x04675f0 _ZN3per6Kuribo9makeClipsEv
__attribute__((used)) void Kuribo::makeClips() noexcept {
    mAnimation = makeAnimation(this, NAME("Kuribo:SklAnimComp"), mModel);
    Bones* bones = mAnimation->bones();
    for (size_t i = 0; i < 4; i++) mClips[i] = makeClip<2>(findClip(mArchive, cKuriboClips[i]), bones);
}
}
