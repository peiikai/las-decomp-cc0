// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct C_72e90 : Resident<0x2a8> {                 // size 0x410
    C_72e90(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~C_72e90() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    char _2e8[0x28]; long m310 = 0; char _318[0x8]; StepsPart<2> m320; long m3f0 = 0; char m3f8 = 0; char m3f9 = 1; char m3fa = 0;
    char _3fb[0x5]; long m400 = 0;
};
static_assert(sizeof(C_72e90) == 0x410, "");
struct C_84260 : Resident<0x2a8> {                 // size 0x2d0
    C_84260(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~C_84260() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; int m2c8 = -1; char m2cc = 0;
};
static_assert(sizeof(C_84260) == 0x2d0, "");
struct C_5b0980 : Resident<0x2a8> {                 // size 0x300
    C_5b0980(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_5b0980() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    long m2e8 = 0; long m2f0 = 0;
};
static_assert(sizeof(C_5b0980) == 0x300, "");
extern char a_1bdb6e8[]; extern long g_1cc6e10[];
struct C_923d70 : Resident<0x2a8> {                 // size 0xa80
    C_923d70(const LevelArg& arg) : Resident<0x2a8>(arg) {}
    ~C_923d70() override;
    long m2a8 = (long)a_1bdb6e8; long m2b0[0x6c] = {}; StepsPart<15> m610; nn::util::Vector3f m9b0 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m9c0 = nn::util::Vector3f::ConstantZero; long m9d0 = 0; long m9d8 = 0; long m9e0 = 0; long m9e8 = 0;
    long m9f0 = 0; long m9f8 = 0; int ma00 = (int)0x3f800000; char _a04[0x4]; long ma08 = 0; long ma10 = 0; char _a18[0x8];
    long ma20 = g_1cc6e10[0]; long ma28 = g_1cc6e10[1]; long ma30 = g_1cc6e10[2]; long ma38 = g_1cc6e10[3]; long ma40 = g_1cc6e10[4];
    long ma48 = g_1cc6e10[5]; long ma50 = 0; long ma58 = 0; long ma60 = 0; char ma68[0xe] = {}; char _a76[0x2]; LimitPart ma78;
};
static_assert(sizeof(C_923d70) == 0xa80, "");
struct C_985210 : Resident<0x2a8> {                 // size 0x2c0
    C_985210(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_985210() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_985210) == 0x2c0, "");
struct C_9c6220 : Resident<0x2a8> {                 // size 0x2c0
    C_9c6220(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_9c6220() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_9c6220) == 0x2c0, "");
struct C_9dab20 : Resident<0x2a8> {                 // size 0x2c0
    C_9dab20(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_9dab20() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_9dab20) == 0x2c0, "");
struct C_9fb4f0 : Resident<0x2a8> {                 // size 0x2c0
    C_9fb4f0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_9fb4f0() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_9fb4f0) == 0x2c0, "");
struct C_a41c20 : Resident<0x2a8> {                 // size 0x2d0
    C_a41c20(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_a41c20() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0;
};
static_assert(sizeof(C_a41c20) == 0x2d0, "");
extern char a_1c02cf0[];
struct C_bec5d0 : Resident<0x2a8> {                 // size 0x4a0
    C_bec5d0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_bec5d0() override;
    char _2a8[0x8]; long m2b0 = (long)a_1c02cf0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char _2d8[0x28];
    char m300 = 1; char _301[0xf]; long m310 = 0; long m318 = 0; long m320 = 0; long m328 = 0; long m330 = 0; long m338 = 0;
    long m340 = 0; long m348 = 0; long m350 = 0; long m358 = 0; long m360 = 0; long m368 = 0; long m370 = 0; long m378 = 0;
    short m380 = 0; char _382[0x6]; long m388 = 0; long m390 = 0; long m398 = 0; long m3a0 = 0; long m3a8 = 0; long m3b0 = 0;
    char _3b8[0x8]; StepsPart<2> m3c0; int m490 = -1; char m494 = 0;
};
static_assert(sizeof(C_bec5d0) == 0x4a0, "");
struct C_c07940 : Resident<0x2a8> {                 // size 0x2c0
    C_c07940(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_c07940() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_c07940) == 0x2c0, "");
struct C_e25360 : Resident<0x2a8> {                 // size 0x2c0
    C_e25360(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x4001; }
    ~C_e25360() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_e25360) == 0x2c0, "");
struct C_e36e00 : Resident<0x2a8> {                 // size 0x2c0
    C_e36e00(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x4001; }
    ~C_e36e00() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_e36e00) == 0x2c0, "");
}

template std::shared_ptr<Object> createOnly<per::C_72e90>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_84260>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_5b0980>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_923d70>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_985210>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_9c6220>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_9dab20>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_9fb4f0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_a41c20>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_bec5d0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_c07940>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_e25360>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_e36e00>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0072e90 _Z10createOnlyIN3per7C_72e90EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x05b0980 _Z10createOnlyIN3per8C_5b0980EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x09c6220 _Z10createOnlyIN3per8C_9c6220EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x09fb4f0 _Z10createOnlyIN3per8C_9fb4f0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0a41c20 _Z10createOnlyIN3per8C_a41c20EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0bec5d0 _Z10createOnlyIN3per8C_bec5d0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0e25360 _Z10createOnlyIN3per8C_e25360EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0e36e00 _Z10createOnlyIN3per8C_e36e00EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
