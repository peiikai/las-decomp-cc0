// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py and finished by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define World EnemyWorld       // the world under another name: its counts are not those of the other creators
#include "actor/EnemyCreator.h"

namespace per {
extern long g_1c93de8[];
struct C_5b1820 : EnemyWith<0x10, 0x103> {                 // size 0x16b0
    C_5b1820(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_5b1820() override;
    long mff0 = 0; long mff8 = 0; long m1000 = 0; long m1008 = 0; long m1010 = 0; long m1018 = 0; long m1020 = 0; long m1028 = 0;
    long m1030 = 0; long m1038 = 0; long m1040 = 0; long m1048 = 0; long m1050 = 0; long m1058 = 0; long m1060 = 0; long m1068 = 0;
    long m1070 = 0; long m1078 = 0; long m1080 = 0; long m1088 = 0; long m1090 = 0; long m1098 = 0; long m10a0 = 0; long m10a8 = 0;
    long m10b0 = 0; long m10b8 = 0; StepsPart<15> m10c0; char m1460 = 15; char _1461[0x3]; int m1464 = (int)0xbf800000; short m1468 = 0;
    short m146a = -1; LimitPart m146c; char _1474[0x4]; long m1478 = 0; long m1480 = 0; long m1488 = 0; long m1490 = 0; char _1498[0x8];
    Turn m14a0{0x38e38e3, 1.0f, false}; nn::util::Quaternion m14e0 = nn::util::Quaternion::ConstantIdentity; int m14f0 = 0; char m14f4 = 0;
    char _14f5[0xb]; StepsPart<5> m1500; char m1670 = 5; char _1671[0x7]; char m1678[0x15] = {}; char _168d[0x3];
    long m1690 = 0; long m1698 = 0; long m16a0 = 0;
};
static_assert(sizeof(C_5b1820) == 0x16b0, "");
}

template std::shared_ptr<Object> createOnly<per::C_5b1820>(const std::shared_ptr<World>&, const per::Param*);
// family 0x05b1820 _Z10createOnlyIN3per8C_5b1820EENSt3__110shared_ptrI6ObjectEERKNS3_I10EnemyWorldEEPKNS0_5ParamE
