// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Takes the place of enemy_1a32a0.cpp, whose members it has with their groups corrected.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define Object EnemyObject       // the common base class, under another name: its counts are not those of the other creators
#define CREATE_APART           // create() stays a function here
#include "actor/EnemyCreator.h"

namespace per {
// A part with a table of its own (0x1b517f8), set after the members of its base class.
struct KeptBase { KeptBase() {} virtual ~KeptBase() {} long _8 = 0, _10 = 0, _18 = 0, _20 = 0, _28 = 0, _30 = 0, _38 = 0, _40 = 0; int _48 = 0; long _50 = 0, _58 = 0, _60 = 0, _68 = 0; short _70 = 0; };
struct Kept : KeptBase { Kept() {} ~Kept() override; };
// The last members, set from the end to the start.
struct EndPart { EndPart() { _28 = 0; _0 = 0; _26 = 0; _24 = 0; _20 = 0; } int _0; char _4[0x1c]; int _20; short _24; char _26; int _28; };
struct Enemy_1a32a0 : EnemyWith<0x10, 0x103> {                 // size 0x16d0
    Enemy_1a32a0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) { mTraits |= 0x1; m1480.mIsOn = true; }
    ~Enemy_1a32a0() override;
    StepsPart<19> mff0; int m1470 = (int)0xbf800000; short m1474 = 0; short m1476 = -1; char _1478[0x8];
    Turn m1480{0xffffff0, 0.5f, false}; int m14c0 = (int)0x3e4ccccd; char _14c4[0x2c]; long m14f0 = 0; long m14f8 = 0; long m1500 = 0; long m1508 = 0; long m1510 = 0; long m1518 = 0; long m1520 = 0; long m1528 = 0; long m1530 = 0; long m1538 = 0; long m1540 = 0; long m1548 = 0; long m1550 = 0; long m1558 = 0; long m1560 = 0; long m1568 = 0; long m1570 = 0; long m1578 = 0; long m1580 = 0; long m1588 = 0; long m1590 = 0; long m1598 = 0; long m15a0 = 0; long m15a8 = 0; long m15b0 = 0; long m15b8 = 0; long m15c0 = 0; long m15c8 = 0; long m15d0 = 0; long m15d8 = 0; long m15e0 = 0; long m15e8 = 0; long m15f0 = 0; long m15f8 = 0; long m1600 = 0; long m1608 = 0; long m1610 = 0; long m1618 = 0; int m1620 = 0; char _1624[0x4];
    Kept m1628; EndPart m16a0;
};
static_assert(sizeof(Enemy_1a32a0) == 0x16d0, "");
}

template std::shared_ptr<Object> createOnly<per::Enemy_1a32a0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x01a32a0 _ZN7FactoryIN3per12Enemy_1a32a0EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per12Enemy_1a32a0EENSt3__110shared_ptrI11EnemyObjectEERKNS3_I5WorldEEPKNS0_5ParamE
