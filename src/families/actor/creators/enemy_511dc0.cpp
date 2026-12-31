// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct C_511dc0 : EnemyWith<0x10, 0x103> {                 // size 0x14a0
    C_511dc0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_511dc0() override;
    long mff0[14] = {}; StepsPart<15> m1060; long m1400[0x12] = {}; int m1490 = (int)0xbf800000; short m1494 = 0; short m1496 = -1;
    short m1498 = 1;
};
static_assert(sizeof(C_511dc0) == 0x14a0, "");
}

template std::shared_ptr<Object> createOnly<per::C_511dc0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0511dc0 _Z10createOnlyIN3per8C_511dc0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
