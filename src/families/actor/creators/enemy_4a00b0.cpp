// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct C_4a00b0 : EnemyWith<0x10, 0x103> {                 // size 0x1670
    C_4a00b0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_4a00b0() override;
    StepsPart<19> mff0; Turn m1470{0x38e38e3, 0.5f, false}; long m14b0 = (long)0xffff0000bf800000; short m14b8 = 0; char _14ba[0x6];
    long m14c0[0x28] = {}; short m1600 = 4; char _1602[0x1e]; char m1620 = 0; char _1621[0x7]; std::shared_ptr<Thing> m1628;
    char _1638[0x28]; int m1660 = 0;
};
static_assert(sizeof(C_4a00b0) == 0x1670, "");
}

template std::shared_ptr<Object> createOnly<per::C_4a00b0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x04a00b0 _Z10createOnlyIN3per8C_4a00b0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
