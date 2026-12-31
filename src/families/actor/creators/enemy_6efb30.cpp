// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
// A time limit with an id (-1: none) and a state.
struct Timed { Timed() { mId = -1; mTime = -1.0f; mState = 0; } float mTime; short mState, mId; };
// Where something is: position, rotation and scale.
struct Pose {
    nn::util::Vector3f mPosition = nn::util::Vector3f::ConstantZero;
    nn::util::Quaternion mRotation = nn::util::Quaternion::ConstantIdentity;
    nn::util::Vector3f mScale = nn::util::Vector3f::ConstantOne;
};
struct C_6efb30 : EnemyWith<0x10, 0x103> {                 // size 0x1b20
    C_6efb30(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_6efb30() override;
    StepsPart<12> mff0; Timed m12f0; long m12f8 = 0; int m1300 = 0;
    char _1304[0x4]; long m1308[0x28] = {}; char _1448[0x8]; Pose m1450[30];
    short m19f0 = 0; char _19f2[0x6]; long m19f8[0x24] = {};
};
static_assert(sizeof(C_6efb30) == 0x1b20, "");
}

template std::shared_ptr<Object> createOnly<per::C_6efb30>(const std::shared_ptr<World>&, const per::Param*);
// family 0x06efb30 _Z10createOnlyIN3per8C_6efb30EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
