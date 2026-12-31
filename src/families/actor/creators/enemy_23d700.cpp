// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct C_23d700 : EnemyWith<0x10, 0x103> {                 // size 0x15b0
    C_23d700(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_23d700() override;
    long mff0 = 0; long mff8 = 0; long m1000 = 0; long m1008 = 0; long m1010 = 0; long m1018 = 0; long m1020 = 0; long m1028 = 0;
    long m1030 = 0; long m1038 = 0; long m1040 = 0; long m1048 = 0; long m1050 = 0; long m1058 = 0; long m1060 = 0; long m1068 = 0;
    long m1070 = 0; long m1078 = 0; long m1080 = 0; long m1088 = 0; StepsPart<16> m1090; char m1470 = (char)0x10; char _1471[0x3];
    int m1474 = (int)0xbf800000; short m1478 = 0; short m147a = -1; int m147c = (int)0xbf800000; short m1480 = 0; short m1482 = -1;
    LimitPart m1484; LimitPart m148c; int m1494 = (int)0xbf800000; short m1498 = 0; short m149a = -1; char _149c[0x4]; long m14a0 = 0;
    long m14a8 = 0; long m14b0 = 0; long m14b8 = 0; Turn m14c0{0x38e38e3, 1.0f, false}; char m1500 = 0; char _1501[0x7];
    std::shared_ptr<Thing> m1508; ListPart m1518; long m1538[4] = {}; char _1558[0x8]; ListPart m1560; long m1580 = 0; long m1588 = 0;
    long m1590 = 0; long m1598 = 0; char _15a0[0x10];
};
static_assert(sizeof(C_23d700) == 0x15b0, "");
}

template std::shared_ptr<Object> createOnly<per::C_23d700>(const std::shared_ptr<World>&, const per::Param*);
// family 0x023d700 _Z10createOnlyIN3per8C_23d700EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
