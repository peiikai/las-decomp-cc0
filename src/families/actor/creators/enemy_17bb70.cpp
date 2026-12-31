// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define World EnemyWorld       // the world under another name: its counts are not those of the other creators
#include "actor/EnemyCreator.h"

namespace per {
struct C_17bb70 : EnemyWith<0x10, 0x103> {                 // size 0x16e0
    C_17bb70(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_17bb70() override;
    StepsPart<12> mff0; long m12f0[0x14] = {}; long m1390[0x14] = {}; StateOf<PathWork> m1430;
    char _1468[0x18]; StepsPart<4> m1480; long m15c0 = 0; long m15c8 = 0; long m15d0 = 0; long m15d8 = 0; long m15e0 = 0;
    long m15e8 = 0; long m15f0 = 0; long m15f8 = 0; char m1600 = 0; char _1601[0x3]; int m1604 = 0; char m1608 = 0; char _1609[0x7];
    long m1610 = 0; long m1618 = 0; long m1620 = 0; long m1628 = 0; long m1630 = 0; long m1638 = 0; long m1640 = 0; long m1648 = 0;
    long m1650 = 0; long m1658 = 0; long m1660 = 0; long m1668 = 0; char m1670 = 10; char m1671 = 0; char _1672[0x2]; int m1674 = -1;
    int m1678 = -1; char m167c = 1; char m167d = 0; char _167e[0x2]; Pieces m1680; Smooth m16a8; long m16b0 = 0; char m16b8[0xd] = {};
    char _16c5[0x3]; int m16c8 = 0; char m16cc = 0; char _16cd[0x3]; int m16d0 = 0; char m16d4 = 0;
};
static_assert(sizeof(C_17bb70) == 0x16e0, "");
}

template std::shared_ptr<Object> createOnly<per::C_17bb70>(const std::shared_ptr<World>&, const per::Param*);
// family 0x017bb70 _Z10createOnlyIN3per8C_17bb70EENSt3__110shared_ptrI6ObjectEERKNS3_I10EnemyWorldEEPKNS0_5ParamE
