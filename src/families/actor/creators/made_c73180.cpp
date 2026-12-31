// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Tuning { float mValues[10]; };                        // constants; the class made at 0xc110c0 is the same with other values (0x16ffc1c), 0xc73180 has 0x170050c
extern const Tuning g_170050c;
struct Countdown { float mTime = -1.0f; short _4 = 0, mId = -1; };
struct Base_c73180 : Resident<0x2a8> {
    Base_c73180(const LevelArg& arg) : Resident<0x2a8>(arg), m2e0(arg.settings._10) { mTraits |= 0x1001; }
    ~Base_c73180() override;
    const Tuning* mTuning = &g_170050c; std::shared_ptr<Thing> m2b0; std::shared_ptr<Thing> m2c0; std::shared_ptr<Thing> m2d0; int m2e0; Countdown m2e4; Countdown m2ec;
};
struct Stage_c73180 : Base_c73180 {
    Stage_c73180(const LevelArg& arg) : Base_c73180(arg) {}
    ~Stage_c73180() override;
    bool m2f4 = false; std::shared_ptr<Thing> m2f8;
};
struct Made_c73180 : Stage_c73180 {
    Made_c73180(const LevelArg& arg) : Stage_c73180(arg) {}
    ~Made_c73180() override;
};
static_assert(sizeof(Made_c73180) == 0x310, "");
}

template std::shared_ptr<Object> createOnly<per::Made_c73180>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0c73180 _Z10createOnlyIN3per11Made_c73180EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
