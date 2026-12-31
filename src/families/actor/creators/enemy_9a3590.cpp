// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py and finished by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
extern char a_1b51a70[];
struct C_9a3590 : EnemyWith<0x10, 0x103> {                 // size 0x15f0
    C_9a3590(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) { mTraits = (mTraits & ~0x102) | 0x801; }
    ~C_9a3590() override;
    long mff0[0x24] = {}; nn::util::Vector3f m1110 = nn::util::Vector3f::ConstantZero; long m1120 = 0; int m1128 = 0; char _112c[0x4];
    long m1130[2] = {}; StepsPart<17> m1140; char m1550 = 0; char m1551 = 0; char m1552 = 0; char m1553 = 0; char m1554 = 0;
    char m1555 = 0; char _1556[0x2]; long m1558[12] = {}; char _15b8[0x8]; long m15c0 = (long)a_1b51a70; char _15c8[0x18];
    int m15e0 = 0; char m15e4 = 0;
};
static_assert(sizeof(C_9a3590) == 0x15f0, "");
}

template std::shared_ptr<Object> createOnly<per::C_9a3590>(const std::shared_ptr<World>&, const per::Param*);
// family 0x09a3590 _Z10createOnlyIN3per8C_9a3590EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
