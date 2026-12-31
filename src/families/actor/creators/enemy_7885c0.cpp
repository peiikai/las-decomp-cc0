// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py and finished by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define World EnemyWorld       // the world under another name: its counts are not those of the other creators
#include "actor/EnemyCreator.h"

namespace per {
struct C_7885c0 : EnemyWith<0x10, 0x103> {                 // size 0x18c0
    C_7885c0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_7885c0() override;
    StepsPart<20> mff0; long m14b0[0x26] = {}; Turn m15e0{0xe38e38e, 0.5f, false}; short m1620 = 8; char m1622 = 0; char _1623[0x1];
    int m1624 = 0; char m1628 = 0; char _1629[0x3]; int m162c = 0; char m1630 = 0; char _1631[0x3]; int m1634 = 0; char m1638 = 0;
    char _1639[0x3]; int m163c = 0; char m1640 = 0; char _1641[0x7]; long m1648 = 0; long m1650 = 0; long m1658 = 0; long m1660 = 0;
    char _1668[0x18]; StepsPart<5> m1680; long m17f0 = 0; long m17f8 = 0; long m1800 = 0; long m1808 = 0; long m1810 = 0;
    long m1818 = 0; long m1820 = 0; long m1828 = 0; long m1830 = 0; long m1838 = 0; long m1840 = 0; long m1848 = 0; char m1850 = 5;
    char _1851[0x3]; int m1854 = 0; int m1858 = 0; int m185c = 0; int m1860 = 0; int m1864 = (int)0x3f800000; int m1868 = 0;
    int m186c = (int)0x3dcccccd; int m1870 = (int)0x3dcccccd; int m1874 = (int)0x3dcccccd; int m1878 = (int)0x3dcccccd;
    int m187c = (int)0x3dcccccd; int m1880 = (int)0x3dcccccd; short m1884 = 0; char _1886[0x2]; TailPart m1888; char m1898[0x15] = {}; char _18ad[0x3]; int m18b0 = 0;
    short m18b4 = 0;
};
static_assert(sizeof(C_7885c0) == 0x18c0, "");
}

template std::shared_ptr<Object> createOnly<per::C_7885c0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x07885c0 _Z10createOnlyIN3per8C_7885c0EENSt3__110shared_ptrI6ObjectEERKNS3_I10EnemyWorldEEPKNS0_5ParamE
