// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define World EnemyWorld       // the world under another name: its counts are not those of the other creators
#include "actor/EnemyCreator.h"

namespace per {
template <> inline NamesPart<17>::~NamesPart() {}            // only one class has 17 steps: both are inlined in the clean-up
template <> inline StepsPart<17>::~StepsPart() {}
struct Companion;                                            // guess: whatever the five pointers hold
struct E_59c2c0 : EnemyWith<0x10, 0x103> {                 // size 0x1490
    E_59c2c0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {
        m1420.resize(5);
        m1454 = 8.1f;
        m1458 = 8.1f;
    }
    ~E_59c2c0() override;
    long mff0[2] = {}; StepsPart<17> m1000; long m1410 = 0; long m1418 = 0; std::vector<std::shared_ptr<Companion>> m1420; char _1438[0x18];
    int m1450 = 0; float m1454, m1458; int m145c[2] = {}; short m1464 = 0; long m1468 = 0; long m1470 = 0; long m1478 = 0; long m1480 = 0; char m1488 = 0;
};
static_assert(sizeof(E_59c2c0) == 0x1490, "");
}

template std::shared_ptr<Object> createOnly<per::E_59c2c0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x059c2c0 _Z10createOnlyIN3per8E_59c2c0EENSt3__110shared_ptrI6ObjectEERKNS3_I10EnemyWorldEEPKNS0_5ParamE
