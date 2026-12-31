// Like animations.cpp: here the names of the clips are texts with a fixed size, and a clip that is not in the file is left out.
// Names are guesses; the texts are from the game.
// build: lto
// level: O3
#include "actor/SkeletonClips.h"
#include "engine/FixedString.h"
#include <array>

namespace per {
struct NamedArchive : Archive {};                                   // the same classes, with run counts of their own
struct NamedAnimation : Animation {};
template <int cClips> struct Filed : Node {
    char _88[0x130 - 0x88];
    std::shared_ptr<NamedArchive> mFile;                            // 0x130
    char _140[cClips - 0x140];
};
struct HiploopHover : Filed<0x1360> { void makeClips(); std::array<std::shared_ptr<MotionClip<3>>, 11> mClips; char _gap[0x40]; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x03e8710 _ZN3per12HiploopHover9makeClipsEv
__attribute__((used)) void HiploopHover::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("HiploopHover:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"pop", "wait", "walk", "turn", "stop", "stop_lp", "walk", "turn", "re_stop", "damage", "dead"};
    for (size_t i = 0; i < 11; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<3>(source, mAnimation->bones());
    }
}
struct Mimic : Filed<0x1320> { void makeClips(); std::array<std::shared_ptr<MotionClip<3>>, 4> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x0500d40 _ZN3per5Mimic9makeClipsEv
__attribute__((used)) void Mimic::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("Mimic:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"wait_l", "wait_r", "run_l", "run_r"};
    for (size_t i = 0; i < 4; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<3>(source, mAnimation->bones());
    }
}
struct UnevenSwitch : Filed<0x380> { void makeClips(); std::array<std::shared_ptr<MotionClip<3>>, 4> mClips; char _gap[0x8]; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x0cb7880 _ZN3per12UnevenSwitch9makeClipsEv
__attribute__((used)) void UnevenSwitch::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("UnevenSwitch::SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"on_wait", "on", "off_wait", "off"};
    for (size_t i = 0; i < 4; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<3>(source, mAnimation->bones());
    }
}
struct Bat : Filed<0x3c0> { void makeClips(); std::array<std::shared_ptr<MotionClip<3>>, 4> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x0a85e00 _ZN3per3Bat9makeClipsEv
__attribute__((used)) void Bat::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("SkeletalAnimationCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"wait", "attack_st", "attack", "attack_ed"};
    for (size_t i = 0; i < 4; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<3>(source, mAnimation->bones());
    }
}
struct Rola : Filed<0x1240> { void makeClips(); std::array<std::shared_ptr<MotionClip<3>>, 8> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x0622610 _ZN3per4Rola9makeClipsEv
__attribute__((used)) void Rola::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("Rola:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"wait", "jump_st", "jump", "jump_ed", "push", "damage", "dead_st", "dead"};
    for (size_t i = 0; i < 8; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<3>(source, mAnimation->bones());
    }
}
struct DeguArmos : Filed<0x1320> { void makeClips(); std::array<std::shared_ptr<MotionClip<3>>, 16> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x026ec00 _ZN3per9DeguArmos9makeClipsEv
__attribute__((used)) void DeguArmos::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("DeguArmos:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"wait_00", "start_00", "dead", "wait_01", "walk_01", "jump_st_01", "jump_lp_01", "jump_ed_01", "damage_01", "guard_01", "wait_02", "walk_02", "jump_st_02", "jump_lp_02", "jump_ed_02", "damage_02"};
    for (size_t i = 0; i < 16; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<3>(source, mAnimation->bones());
    }
}
struct Karakoro : Filed<0x1590> { void makeClips(); std::array<std::shared_ptr<MotionClip<3>>, 11> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x04444e0 _ZN3per8Karakoro9makeClipsEv
__attribute__((used)) void Karakoro::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("Karakoro:SklAnimComp"), mModel);
    static const engine::FixedString<20> cNames[] = {"wait", "move", "spin_attack", "shell_close", "shell_close_wait", "shell_open", "hole_in", "hole_wait", "hole_tremble", "hole_out", "dead"};
    for (size_t i = 0; i < 11; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<3>(source, mAnimation->bones());
    }
}
struct Hover : Filed<0x1320> { void makeClips(); std::array<std::shared_ptr<MotionClip<4>>, 2> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x0423b80 _ZN3per5Hover9makeClipsEv
__attribute__((used)) void Hover::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("Hover:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"wait", "walk"};
    for (size_t i = 0; i < 2; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<4>(source, mAnimation->bones());
    }
}
struct Pawn : Filed<0x1320> { void makeClips(); std::array<std::shared_ptr<MotionClip<4>>, 2> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x056ae50 _ZN3per4Pawn9makeClipsEv
__attribute__((used)) void Pawn::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("Pawn:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"wait", "walk"};
    for (size_t i = 0; i < 2; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<4>(source, mAnimation->bones());
    }
}
struct Heiho : Filed<0x1320> { void makeClips(); std::array<std::shared_ptr<MotionClip<4>>, 2> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x03a3710 _ZN3per5Heiho9makeClipsEv
__attribute__((used)) void Heiho::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("Heiho:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"wait", "run"};
    for (size_t i = 0; i < 2; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<4>(source, mAnimation->bones());
    }
}
struct HookBridge : Filed<0x3b0> { void makeClips(); std::array<std::shared_ptr<MotionClip<4>>, 3> mClips; std::shared_ptr<Model> mModel; std::shared_ptr<NamedAnimation> mAnimation; };
// family 0x0bb36d0 _ZN3per10HookBridge9makeClipsEv
__attribute__((used)) void HookBridge::makeClips() {
    std::shared_ptr<NamedArchive> file = mFile;
    mAnimation = makeAnimation<NamedAnimation>(this, NAME("HookBridge:SklAnimCom"), mModel);
    static const engine::FixedString<16> cNames[] = {"close_wait", "open", "open_wait"};
    for (size_t i = 0; i < 3; i++) {
        ClipSource source = findClip(file.get(), cNames[i].mText);
        mClips.at(i);                                               // the index is checked first
        if (source.mMore) mClips[i] = makeClip<4>(source, mAnimation->bones());
    }
}
}
