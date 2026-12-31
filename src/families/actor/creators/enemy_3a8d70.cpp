// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py and finished by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
// Cleared as a whole, then its own initialisers run: that is what m14c0() does with a class without a constructor of its own.
struct Z_3a8d70 { long a[24]; nn::util::Vector3f v = nn::util::Vector3f::ConstantZero; int i = 0; short s = 0; long l; };
struct C_3a8d70 : EnemyWith<0x10, 0x103> {                 // size 0x15b0
    C_3a8d70(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg), m14c0() {}
    ~C_3a8d70() override;
    long mff0[10] = {}; StepsPart<18> m1040; int m1490 = 0; char m1494 = 0; char _1495[0x3]; int m1498 = 0; char _149c[0x4];
    nn::util::Vector3f m14a0 = nn::util::Vector3f::ConstantZero; long m14b0 = (long)0x3f80000000000000; int m14b8 = 0; short m14bc = 0;
    char _14be[0x2]; Z_3a8d70 m14c0;
    char m15a0 = 0;
};
static_assert(sizeof(C_3a8d70) == 0x15b0, "");
}

template std::shared_ptr<Object> createOnly<per::C_3a8d70>(const std::shared_ptr<World>&, const per::Param*);
// family 0x03a8d70 _Z10createOnlyIN3per8C_3a8d70EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
