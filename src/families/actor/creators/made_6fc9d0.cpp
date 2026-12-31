// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Takes the place of enemy_6fc9d0.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct Enemy_6fc9d0 : EnemyWith<0x10, 0x103> {                 // size 0x14e0
    Enemy_6fc9d0(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) { m1430 = 0; m13d0 = 0; m13f0 = 0; m13f4 = 0; m13f8 = 0; m1410 = 0; m1414 = 0; m1418 = 0; for (long& x : m1438) x = 0; m14d8 = 0; m141c = -1; }
    ~Enemy_6fc9d0() override;
    long mff0[8] = {}; StepsPart<15> m1030; short m13d0; char _13d2[0x1e]; float m13f0, m13f4, m13f8; char _13fc[0x14];
    float m1410, m1414, m1418; int m141c; char _1420[0x10]; int m1430; char _1434[0x4]; long m1438[20]; char m14d8;
};
static_assert(sizeof(Enemy_6fc9d0) == 0x14e0, "");
}

template std::shared_ptr<Object> createOnly<per::Enemy_6fc9d0>(const std::shared_ptr<World>&, const per::Param*);
// family 0x06fc9d0 _Z10createOnlyIN3per12Enemy_6fc9d0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
