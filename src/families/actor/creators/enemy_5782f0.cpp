// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct C_5782f0 : EnemyWith<0x10, 0x103> {                 // size 0x14c0
    C_5782f0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_5782f0() override;
    long mff0[14] = {}; StepsPart<15> m1060; long m1400 = 0; int m1408 = 0; char _140c[0x4];
    nn::util::Vector3f m1410 = nn::util::Vector3f::ConstantZero; char m1420 = 0; char _1421[0x7]; long m1428 = 0; long m1430 = 0;
    long m1438 = 0; long m1440 = 0; long m1448 = 0; long m1450 = 0; long m1458 = 0; long m1460 = 0; long m1468 = 0; long m1470 = 0;
    long m1478 = 0; long m1480 = 0; long m1488 = 0; long m1490 = 0; long m1498 = 0; long m14a0 = 0; long m14a8 = 0; long m14b0 = 0;
};
static_assert(sizeof(C_5782f0) == 0x14c0, "");
}

template std::shared_ptr<Object> createOnly<per::C_5782f0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x05782f0 _Z10createOnlyIN3per8C_5782f0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
