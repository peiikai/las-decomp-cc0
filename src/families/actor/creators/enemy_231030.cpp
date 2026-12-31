// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py and finished by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct TimePart { TimePart() { mId = -1; mTime = -1.0f; mIsOn = 0; } float mTime; short mIsOn, mId; };       // like LimitPart
struct C_231030 : EnemyWith<0x10, 0x103> {                 // size 0x15b0
    C_231030(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) { mTraits |= 0x1; }
    ~C_231030() override;
    StepsPart<16> mff0; TimePart m13d0; char _13d8[0x8];
    Turn m13e0{0xe38e380, 0.5f, false}; int m1420 = (int)0x3e4ccccd; char _1424[0x1c]; char m1440[0x141] = {}; char m1581 = 1;
    char _1582[0x2]; int m1584 = (int)0xbf800000; short m1588 = 0; short m158a = -1; int m158c = (int)0xbf800000; short m1590 = 0;
    short m1592 = -1; char _1594[0x4]; long m1598 = 0; long m15a0 = 0; long m15a8 = 0;
};
static_assert(sizeof(C_231030) == 0x15b0, "");
}

template std::shared_ptr<Object> createOnly<per::C_231030>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0231030 _Z10createOnlyIN3per8C_231030EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
