// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py and finished by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/EnemyCreator.h"

namespace per {
struct Rate { float a = 0.2f, b = -1.0f; char on = 1; };       // meaning not known
struct C_7ac140 : EnemyWith<0x10, 0x103> {                 // size 0x15c0
    C_7ac140(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {}
    ~C_7ac140() override;
    long mff0 = 0; long mff8 = 0; long m1000 = 0; long m1008 = 0; long m1010 = 0; long m1018 = 0; long m1020 = 0; long m1028 = 0;
    long m1030 = 0; long m1038 = 0; long m1040 = 0; long m1048 = 0; long m1050 = 0; long m1058 = 0; long m1060 = 0; long m1068 = 0;
    long m1070 = 0; long m1078 = 0; long m1080 = 0; long m1088 = 0; long m1090 = 0; long m1098 = 0; long m10a0 = 0; long m10a8 = 0;
    long m10b0 = 0; long m10b8 = 0; long m10c0 = 0; long m10c8 = 0; StepsPart<17> m10d0; char m14e0 = (char)0x11; char _14e1[0x3];
    int m14e4 = (int)0xbf800000; short m14e8 = 0; short m14ea = -1; char _14ec[0x4]; long m14f0 = 0; long m14f8 = 0; long m1500 = 0;
    long m1508 = 0; ListPart m1510; long m1530[4] = {}; char _1550[0x10]; nn::util::Vector3f m1560 = nn::util::Vector3f::ConstantZero;
    Turn m1570{0x38e38e3, 1.0f, false}; int m15b0 = 1; Rate m15b4;
};
static_assert(sizeof(C_7ac140) == 0x15c0, "");
}

template std::shared_ptr<Object> createOnly<per::C_7ac140>(const std::shared_ptr<World>&, const per::Param*);
// family 0x07ac140 _Z10createOnlyIN3per8C_7ac140EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
