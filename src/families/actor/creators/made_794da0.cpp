// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Takes the place of enemy_794da0.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define Object EnemyObject       // the common base class and the world, under other names: their counts are not those of the other creators
#define World EnemyWorld
#define CREATE_APART           // create() stays a function here
#include "actor/EnemyCreator.h"

namespace per {
struct Enemy_794da0 : EnemyWith<0x10, 0x103> {                 // size 0x18a0
    Enemy_794da0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~Enemy_794da0() override;
    StepsPart<20> mff0; long m14b0 = 0; long m14b8 = 0; long m14c0 = 0; long m14c8 = 0; long m14d0 = 0; long m14d8 = 0; long m14e0 = 0;
    long m14e8 = 0; long m14f0 = 0; long m14f8 = 0; long m1500 = 0; long m1508 = 0; long m1510 = 0; long m1518 = 0; long m1520 = 0;
    long m1528 = 0; long m1530 = 0; long m1538 = 0; long m1540 = 0; long m1548 = 0; long m1550 = 0; long m1558 = 0; long m1560 = 0;
    long m1568 = 0; long m1570 = 0; long m1578 = 0; long m1580 = 0; long m1588 = 0; long m1590 = 0; long m1598 = 0; long m15a0 = 0;
    long m15a8 = 0; Turn m15b0{0xe38e38e, 0.5f, false}; short m15f0 = 7; char m15f2 = 0; char _15f3[0x1]; int m15f4 = 0; char m15f8 = 0;
    char _15f9[0x3]; int m15fc = 0; char m1600 = 0; char _1601[0x3]; char m1604 = 0; char _1605[0xb];
    nn::util::Vector3f m1610 = nn::util::Vector3f::ConstantZero; int m1620 = 0; char _1624[0x4]; long m1628 = 0; long m1630 = 0;
    long m1638 = 0; long m1640 = 0; char _1648[0x18]; StepsPart<5> m1660; long m17d0 = 0; long m17d8 = 0; long m17e0 = 0;
    long m17e8 = 0; long m17f0 = 0; long m17f8 = 0; long m1800 = 0; long m1808 = 0; long m1810 = 0; long m1818 = 0; long m1820 = 0;
    long m1828 = 0; char m1830 = 5; char _1831[0x3]; int m1834 = 0; int m1838 = 0; int m183c = 0; int m1840 = 0;
    int m1844 = (int)0x3f800000; int m1848 = 0; int m184c = (int)0x3dcccccd; int m1850 = (int)0x3dcccccd; int m1854 = (int)0x3dcccccd;
    int m1858 = (int)0x3dcccccd; int m185c = (int)0x3dcccccd; int m1860 = (int)0x3dcccccd; short m1864 = 0; char _1866[0x2];
    TailPart m1868; char m1878[0x15] = {};
    char _188d[0x3]; int m1890 = 0;
};
static_assert(sizeof(Enemy_794da0) == 0x18a0, "");
}

template std::shared_ptr<Object> createOnly<per::Enemy_794da0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0794da0 _ZN7FactoryIN3per12Enemy_794da0EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI10EnemyWorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per12Enemy_794da0EENSt3__110shared_ptrI11EnemyObjectEERKNS3_I10EnemyWorldEEPKNS0_5ParamE
