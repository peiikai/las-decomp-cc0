// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py and finished by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct TimePart { TimePart() { mId = -1; mTime = -1.0f; mIsOn = 0; } float mTime; short mIsOn, mId; };       // like LimitPart
extern char a_1b693f8[];
struct C_71ec80 : EnemyWith<0x10, 0x103> {                 // size 0x1540
    C_71ec80(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_71ec80() override;
    StepsPart<14> mff0; TimePart m1360; char m1368 = 0; char m1369 = 0; char m136a = 0;
    char _136b[0x5]; long m1370 = 0; long m1378 = 0; long m1380 = 0; long m1388 = 0; long m1390 = 0; long m1398 = 0;
    long m13a0 = (long)a_1b693f8; int m13a8 = (int)0x3f333333; int m13ac = (int)0x3f333333; long m13b0 = 0; int m13b8 = 0;
    int m13bc = (int)0x2aaaaaaa; int m13c0 = (int)0x15555555; int m13c4 = (int)0xeaaaaaab; int m13c8 = 0; TimePart m13cc; short m13d4 = 0x78; char _13d6[0x8a]; int m1460 = 0; char _1464[0xc];
    long m1470 = 0; long m1478 = 0; long m1480 = 0; long m1488 = 0; long m1490 = 0; long m1498 = 0; long m14a0 = 0; long m14a8 = 0;
    long m14b0 = 0; long m14b8 = 0; long m14c0 = 0; long m14c8 = 0; long m14d0 = 0; long m14d8 = 0; ListPart m14e0; long m1500 = 0;
    long m1508 = 0; long m1510 = 0; long m1518 = 0; char _1520[0x8]; long m1528 = 0; long m1530 = 0;
};
static_assert(sizeof(C_71ec80) == 0x1540, "");
}

template std::shared_ptr<Object> createOnly<per::C_71ec80>(const std::shared_ptr<World>&, const per::Param*);
// family 0x071ec80 _Z10createOnlyIN3per8C_71ec80EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
