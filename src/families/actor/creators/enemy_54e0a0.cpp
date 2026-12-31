// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct C_54e0a0 : EnemyWith<0x10, 0x103> {                 // size 0x1590
    C_54e0a0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) { m1520.mIsOn = true; }
    ~C_54e0a0() override;
    StepsPart<18> mff0; int m1440 = (int)0xbf800000; short m1444 = 0; short m1446 = -1; long m1448 = 0; long m1450 = 0; long m1458 = 0;
    long m1460 = 0; long m1468 = 0; long m1470 = 0; long m1478 = 0; long m1480 = 0; long m1488 = 0; long m1490 = 0; long m1498 = 0;
    long m14a0 = 0; long m14a8 = 0; long m14b0 = 0; long m14b8 = 0; long m14c0 = 0; long m14c8 = 0; long m14d0 = 0; long m14d8 = 0;
    long m14e0 = 0; long m14e8 = 0; long m14f0 = 0; long m14f8 = 0; long m1500 = 0; long m1508 = 0; long m1510 = 0; char _1518[0x8];
    Turn m1520{0xffffff0, 1.0f, false}; char _1560[0x10]; int m1570 = -1; int m1574 = (int)0xbf800000; short m1578 = 0;
    short m157a = -1; char _157c[0x4]; long m1580 = 0; long m1588 = 0;
};
static_assert(sizeof(C_54e0a0) == 0x1590, "");
}

template std::shared_ptr<Object> createOnly<per::C_54e0a0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x054e0a0 _Z10createOnlyIN3per8C_54e0a0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
