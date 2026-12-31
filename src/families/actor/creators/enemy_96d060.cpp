// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
extern char a_1b51a70[];
struct C_96d060 : EnemyWith<0x10, 0x103> {                 // size 0x16b0
    C_96d060(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) { mTraits &= ~0x102; mTraits |= 0x804; }
    ~C_96d060() override;
    int mff0 = 0; char _ff4[0x4]; long mff8[0x22] = {}; char _1108[0x8]; nn::util::Vector3f m1110 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m1120 = nn::util::Vector3f::ConstantZero; long m1130 = 0; char m1138[7] = {}; char _113f[0x1]; long m1140 = 0; char _1148[0x8];
    StepsPart<20> m1150; long m1610 = 0; long m1618 = 0; long m1620 = 0; long m1628 = 0; long m1630 = 0; long m1638 = 0; long m1640 = 0;
    long m1648 = 0; long m1650 = 0; long m1658 = 0; long m1660 = 0; long m1668 = 0; long m1670 = 0; long m1678 = 0;
    long m1680 = (long)a_1b51a70; char _1688[0x18]; int m16a0 = 0; char m16a4 = 0;
};
static_assert(sizeof(C_96d060) == 0x16b0, "");
}

template std::shared_ptr<Object> createOnly<per::C_96d060>(const std::shared_ptr<World>&, const per::Param*);
// family 0x096d060 _Z10createOnlyIN3per8C_96d060EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
