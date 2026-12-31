// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define CREATE_APART           // create() stays a function here
#include "actor/EnemyCreator.h"

namespace per {
struct C_24acb0 : EnemyWith<0x10, 0x103> {                 // size 0x15d0
    C_24acb0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_24acb0() override;
    StepsPart<19> mff0; Turn m1470{0x38e38e3, 0.5f, false}; int m14b0 = (int)0xbf800000; short m14b4 = 0; short m14b6 = -1;
    char _14b8[0x18]; short m14d0 = 0; char _14d2[0x6]; long m14d8 = 0; long m14e0 = 0; long m14e8 = 0; long m14f0 = 0; long m14f8 = 0;
    long m1500 = 0; long m1508 = 0; long m1510 = 0; long m1518 = 0; long m1520 = 0; long m1528 = 0; long m1530 = 0; long m1538 = 0;
    long m1540 = 0; long m1548 = 0; long m1550 = 0; long m1558 = 0; long m1560 = 0; long m1568 = 0; long m1570 = 0; long m1578 = 0;
    long m1580 = 0; long m1588 = 0; long m1590 = 0; long m1598 = 0; long m15a0 = 0; short m15a8 = 0; char _15aa[0x26];
};
static_assert(sizeof(C_24acb0) == 0x15d0, "");
}

template std::shared_ptr<Object> createOnly<per::C_24acb0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x024acb0 _ZN7FactoryIN3per8C_24acb0EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_24acb0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
