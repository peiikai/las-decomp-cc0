// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct C_495ee0 : EnemyWith<0x10, 0x103> {                 // size 0x14b0
    C_495ee0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_495ee0() override;
    long mff0 = 0; long mff8 = 0; long m1000 = 0; long m1008 = 0; long m1010 = 0; long m1018 = 0; long m1020 = 0; long m1028 = 0;
    long m1030 = 0; long m1038 = 0; long m1040 = 0; long m1048 = 0; long m1050 = 0; long m1058 = 0; long m1060 = 0; long m1068 = 0;
    long m1070 = 0; long m1078 = 0; long m1080 = 0; long m1088 = 0; long m1090 = 0; long m1098 = 0; StepsPart<15> m10a0;
    char m1440 = 15; char _1441[0x3]; int m1444 = (int)0xbf800000; short m1448 = 0; short m144a = -1; char _144c[0x4]; long m1450 = 0;
    long m1458 = 0; long m1460 = 0; long m1468 = 0; Turn m1470{0x38e38e3, 1.0f, false};
};
static_assert(sizeof(C_495ee0) == 0x14b0, "");
}

template std::shared_ptr<Object> createOnly<per::C_495ee0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0495ee0 _Z10createOnlyIN3per8C_495ee0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
