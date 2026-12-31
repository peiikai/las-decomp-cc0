// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Tuning { float mValues[10]; };
extern const Tuning g_16ffde4;
struct MotionData { long _0[3]; int _18; float _1c; long _20; int _28, _2c; };
struct Motion : MotionData { Motion() : MotionData() { _1c = 0.5f; _2c = 200; } };
struct Base_c1e7e0 : Resident<0x2a8> {
    Base_c1e7e0(const LevelArg& arg) : Resident<0x2a8>(arg), m2b0(arg.settings._10) { mTraits |= 0x1001; m300 = 0; m302 = 120; }
    ~Base_c1e7e0() override;
    const Tuning* mTuning = &g_16ffde4; int m2b0; std::shared_ptr<Thing> m2b8, m2c8; nn::util::Vector3f m2e0 = nn::util::Vector3f::ConstantZero; float m2f0 = 1.0f, m2f4 = 1.0f, m2f8 = 1.0f, m2fc = 1.0f / 120; short m300, m302; short m304 = 0;
};
struct Stage_c1e7e0 : Base_c1e7e0 {
    Stage_c1e7e0(const LevelArg& arg) : Base_c1e7e0(arg) {}
    ~Stage_c1e7e0() override;
    Motion m308;
};
struct Made_c1e7e0 : Stage_c1e7e0 {
    Made_c1e7e0(const LevelArg& arg) : Stage_c1e7e0(arg) {}
    ~Made_c1e7e0() override;
    std::shared_ptr<Thing> m338; std::shared_ptr<Thing> m348;
};
static_assert(sizeof(Made_c1e7e0) == 0x360, "");
}

template std::shared_ptr<Object> createOnly<per::Made_c1e7e0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0c1e7e0 _Z10createOnlyIN3per11Made_c1e7e0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
