// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct C_67260 : Resident2<0x360> {                 // size 0x370
    C_67260(const LevelArg& arg) : Resident2<0x360>(arg) {}
    ~C_67260() override;
    long m360 = 0; long m368 = 0;
};
static_assert(sizeof(C_67260) == 0x370, "");
struct C_87e90 : Resident<0x2a8> {                 // size 0x4a0
    C_87e90(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x01; m498 = 0; mTraits |= 0x80; }
    ~C_87e90() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    long m2e8 = 0; long m2f0 = 0; char _2f8[0x8]; StepsPart<5> m300; long m470 = 0; int m478 = -1; short m47c = 0; char _47e[0x2];
    int m480 = (int)0xbf800000; short m484 = 0; short m486 = -1; std::shared_ptr<Thing> m488; char m498;
};
static_assert(sizeof(C_87e90) == 0x4a0, "");
struct M_8f490 : Resident<0x2a8> {
    M_8f490(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~M_8f490() override;
    char _2a8[0x8]; StepsPart<2> m2b0; HandlePart m380; char _38c[0x4]; long m390 = 0; long m398 = 0; long m3a0 = 0; int m3a8 = 0;
    char _3ac[0x4]; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; char _3c8[0x8];
};
struct C_8f490 : M_8f490 {                 // size 0x3f0
    C_8f490(const LevelArg& arg) : M_8f490(arg) {}
    ~C_8f490() override;
    nn::util::Vector3f m3d0{1.1754943508222875e-38f, 1.1754943508222875e-38f, 1.1754943508222875e-38f};
    nn::util::Vector3f m3e0{3.4028234663852886e+38f, 3.4028234663852886e+38f, 3.4028234663852886e+38f};
};
static_assert(sizeof(C_8f490) == 0x3f0, "");
struct C_9ce420 : Resident<0x2a8> {                 // size 0x640
    C_9ce420(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_9ce420() override;
    long m2a8 = 0; long m2b0 = 0; char _2b8[0x8]; nn::util::Vector3f m2c0 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m2d0 = nn::util::Vector3f::ConstantZero; nn::util::Vector3f m2e0 = nn::util::Vector3f::ConstantZero;
    long m2f0 = 0; int m2f8 = 6; char m2fc = 0; char _2fd[0x3]; int m300 = 0; char _304[0xc]; StepsPart<13> m310;
};
static_assert(sizeof(C_9ce420) == 0x640, "");
extern char a_1be6ba0[]; extern long g_1cc6e10[];
struct C_9e0b60 : Resident<0x2a8> {                 // size 0x700
    C_9e0b60(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x805; }
    ~C_9e0b60() override;
    long m2a8 = (long)a_1be6ba0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0;
    long m2e0 = 0; char _2e8[0x8]; StepsPart<14> m2f0; nn::util::Vector3f m660 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m670 = nn::util::Vector3f::ConstantZero; long m680 = g_1cc6e10[0]; long m688 = g_1cc6e10[1];
    long m690 = g_1cc6e10[2]; long m698 = g_1cc6e10[3]; long m6a0 = g_1cc6e10[4]; long m6a8 = g_1cc6e10[5]; long m6b0 = 0;
    long m6b8 = 0; long m6c0 = 0; char m6c8[0xe] = {}; char _6d6[0x2]; long m6d8 = 0; int m6e0 = 0; char _6e4[0x4]; long m6e8 = 0;
    long m6f0 = 0;
};
static_assert(sizeof(C_9e0b60) == 0x700, "");
struct C_a16e00 : Resident<0x2a8> {                 // size 0x2c0
    C_a16e00(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_a16e00() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_a16e00) == 0x2c0, "");
struct C_aae290 : Resident<0x2a8> {                 // size 0x480
    C_aae290(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; m400.mIsOn = false; }
    ~C_aae290() override;
    char _2a8[0x8]; StepsPart<3> m2b0; int m3b0 = (int)0xbf800000; short m3b4 = 0; short m3b6 = -1; long m3b8 = 0; long m3c0 = 0;
    char m3c8 = 1; char _3c9[0x3]; int m3cc = (int)0x10348; char _3d0[0x20]; long m3f0 = 1; char _3f8[0x8];
    Turn m400{0x2222220, 0.800000011920929f, false}; int m440 = (int)0x3e4ccccd; char _444[0x4]; long m448 = 0; long m450 = 0;
    long m458 = 0; long m460 = 0; long m468 = 0; long m470 = 0;
};
static_assert(sizeof(C_aae290) == 0x480, "");
struct C_b4f620 : Resident<0x2a8> {                 // size 0x2c0
    C_b4f620(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_b4f620() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_b4f620) == 0x2c0, "");
struct M_c85ad0 : Resident<0x2a8> {
    M_c85ad0(const LevelArg& arg) : Resident<0x2a8>(arg) {}
    ~M_c85ad0() override;
    char _2a8[0x8]; StepsPart<4> m2b0;
};
struct C_c85ad0 : M_c85ad0 {                 // size 0x480
    C_c85ad0(const LevelArg& arg) : M_c85ad0(arg) { mTraits |= 0x1000; }
    ~C_c85ad0() override;
    long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0; char _420[0x10]; int m430 = 0;
    short m434 = 0; char m436 = 4; char _437[0x1]; long m438 = 0; int m440 = -1; char _444[0x4]; short m448 = 0; char _44a[0x2];
    int m44c = 0; char m450 = 0; char _451[0x3]; int m454 = 0; int m458 = 0; char m45c = 0; char m45d = 2; char _45e[0x2]; int m460 = 0;
    short m464 = 0; char _466[0x2]; long m468 = 0; long m470 = 0; char m478 = 0;
};
static_assert(sizeof(C_c85ad0) == 0x480, "");
struct C_c9e820 : Resident<0x2a8> {                 // size 0x300
    C_c9e820(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1000; }
    ~C_c9e820() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    long m2e8 = 0; int m2f0 = -1; int m2f4 = 1; int m2f8 = 0; char m2fc = 3;
};
static_assert(sizeof(C_c9e820) == 0x300, "");
struct C_cba1d0 : Resident<0x2a8> {                 // size 0x420
    C_cba1d0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_cba1d0() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    char _2e8[0x8]; StepsPart<3> m2f0; int m3f0 = (int)0xbf800000; short m3f4 = 0; short m3f6 = -1; long m3f8 = 0; int m400 = -1;
    short m404 = 0; char m406 = 0; char _407[0x1]; long m408 = 0; long m410 = 0;
};
static_assert(sizeof(C_cba1d0) == 0x420, "");
struct C_e29310 : Resident<0x2a8> {                 // size 0x2d0
    C_e29310(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x4001; }
    ~C_e29310() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; int m2c0 = 0;
};
static_assert(sizeof(C_e29310) == 0x2d0, "");
}

template std::shared_ptr<Object> createOnly<per::C_67260>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_87e90>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_8f490>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_9ce420>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_9e0b60>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_a16e00>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_aae290>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_b4f620>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_c85ad0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_c9e820>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_cba1d0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_e29310>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0067260 _Z10createOnlyIN3per7C_67260EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0087e90 _Z10createOnlyIN3per7C_87e90EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x008f490 _Z10createOnlyIN3per7C_8f490EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x09ce420 _Z10createOnlyIN3per8C_9ce420EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0a16e00 _Z10createOnlyIN3per8C_a16e00EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0aae290 _Z10createOnlyIN3per8C_aae290EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0b4f620 _Z10createOnlyIN3per8C_b4f620EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// OPEN: 0x0c85ad0 _Z10createOnlyIN3per8C_c85ad0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0c9e820 _Z10createOnlyIN3per8C_c9e820EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0cba1d0 _Z10createOnlyIN3per8C_cba1d0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0e29310 _Z10createOnlyIN3per8C_e29310EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
