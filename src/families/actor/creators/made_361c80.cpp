// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Takes the place of enemy_361c80.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define Object EnemyObject       // the common base class, under another name: its counts are not those of the other creators
#define CREATE_APART           // create() stays a function here
#include "actor/EnemyCreator.h"

namespace per {
struct Enemy_361c80 : EnemyWith<0x10, 0x103> {                 // size 0x1580
    Enemy_361c80(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~Enemy_361c80() override;
    StepsPart<15> mff0; long m1390[0x18] = {}; Turn m1450{0x38e38e3, 1.0f, false}; short m1490 = 3; char _1492[0x1e]; long m14b0 = 0;
    char _14b8[0x8]; nn::util::Vector3f m14c0 = nn::util::Vector3f::ConstantZero; int m14d0 = 0; char _14d4[0xc];
    nn::util::Vector3f m14e0 = nn::util::Vector3f::ConstantZero; long m14f0[2] = {}; int m1500 = -1; int m1504 = -1; long m1508 = 0;
    long m1510 = 0; char _1518[0x8]; nn::util::Quaternion m1520 = nn::util::Quaternion::ConstantIdentity; nn::util::Quaternion m1530 = nn::util::Quaternion::ConstantIdentity; int m1540 = 0; char m1544 = 0; char _1545[0x3]; int m1548 = 0; char m154c = 0; char _154d[0x3];
    int m1550 = 0; char m1554 = 0; char _1555[0x3]; int m1558 = 0; char m155c = 0; char _155d[0x3]; long m1560 = 0; long m1568 = 0; long m1570 = 0; long m1578 = 0;
};
static_assert(sizeof(Enemy_361c80) == 0x1580, "");
}

template std::shared_ptr<Object> createOnly<per::Enemy_361c80>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0361c80 _ZN7FactoryIN3per12Enemy_361c80EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per12Enemy_361c80EENSt3__110shared_ptrI11EnemyObjectEERKNS3_I5WorldEEPKNS0_5ParamE
