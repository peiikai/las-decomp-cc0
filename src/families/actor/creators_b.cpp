// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct M_345c0 : Resident<0x2a8> {
    M_345c0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~M_345c0() override;
};
struct C_345c0 : M_345c0 {                 // size 0x2c0
    C_345c0(const LevelArg& arg) : M_345c0(arg) { mTraits |= 0x80; }
    ~C_345c0() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_345c0) == 0x2c0, "");
struct C_6cd70 : Resident2<0x360> {                 // size 0x3b0
    C_6cd70(const LevelArg& arg) : Resident2<0x360>(arg) { mTraits |= 0x81; }
    ~C_6cd70() override;
    long m360 = 0; long m368 = 0; long m370 = 0; long m378 = 0; int m380 = 0; char _384[0x4]; long m388 = 0; long m390 = 0;
    long m398 = 0; int m3a0 = 0;
};
static_assert(sizeof(C_6cd70) == 0x3b0, "");
struct C_6f6e0 : Resident<0x2a8> {                 // size 0x2e0
    C_6f6e0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~C_6f6e0() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char m2d8 = 0;
};
static_assert(sizeof(C_6f6e0) == 0x2e0, "");
struct C_7de70 : Resident<0x2a8> {                 // size 0x2c0
    C_7de70(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~C_7de70() override;
    long m2a8 = 0; long m2b0 = 0; int m2b8 = 0;
};
static_assert(sizeof(C_7de70) == 0x2c0, "");
struct C_817a0 : Resident<0x2a8> {                 // size 0x2f0
    C_817a0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~C_817a0() override;
    long m2a8 = 0; long m2b0 = 0; char _2b8[0x8];
    nn::util::Vector3f m2c0{1.1754943508222875e-38f, 1.1754943508222875e-38f, 1.1754943508222875e-38f};
    nn::util::Vector3f m2d0{3.4028234663852886e+38f, 3.4028234663852886e+38f, 3.4028234663852886e+38f}; char m2e0 = 0;
};
static_assert(sizeof(C_817a0) == 0x2f0, "");
struct M_92930 : Resident<0x2a8> {
    M_92930(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~M_92930() override;
    char _2a8[0x8]; StepsPart<2> m2b0; HandlePart m380; char _38c[0x4]; long m390 = 0; long m398 = 0; long m3a0 = 0; int m3a8 = 0;
    char _3ac[0x4]; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0;
};
struct C_92930 : M_92930 {                 // size 0x3d0
    C_92930(const LevelArg& arg) : M_92930(arg) {}
    ~C_92930() override;
};
static_assert(sizeof(C_92930) == 0x3d0, "");
struct C_8f9930 : Resident<0x2a8> {                 // size 0x350
    C_8f9930(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x400; }
    ~C_8f9930() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; char _2c8[0x28]; long m2f0 = 0; long m2f8 = 0; long m300 = 0;
    long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; long m328 = 0; long m330 = 0; long m338 = 0; char m340 = 0;
};
static_assert(sizeof(C_8f9930) == 0x350, "");
struct C_a09710 : Resident<0x2a8> {                 // size 0x2c0
    C_a09710(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_a09710() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(C_a09710) == 0x2c0, "");
struct C_a28030 : Resident<0x2a8> {                 // size 0x3b0
    C_a28030(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_a28030() override;
    std::shared_ptr<Thing> m2a8; char _2b8[0x8]; StepsPart<2> m2c0; int m390 = (int)0xbf800000; short m394 = 0; short m396 = -1;
    char _398[0x8]; nn::util::Vector3f m3a0 = nn::util::Vector3f::ConstantZero;
};
static_assert(sizeof(C_a28030) == 0x3b0, "");
struct C_a90b00 : Resident<0x2a8> {                 // size 0x2d0
    C_a90b00(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_a90b00() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; char m2c8 = 0; char _2c9[0x3]; int m2cc = 0;
};
static_assert(sizeof(C_a90b00) == 0x2d0, "");
struct C_aa8590 : Resident<0x2a8> {                 // size 0x3b0
    C_aa8590(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_aa8590() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char _2d8[0x8]; StepsPart<2> m2e0;
};
static_assert(sizeof(C_aa8590) == 0x3b0, "");
struct C_bd8480 : Resident<0x2a8> {                 // size 0x440
    C_bd8480(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_bd8480() override;
    char _2a8[0x8]; StepsPart<3> m2b0; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0;
    long m3e0 = 0; long m3e8 = 0; long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0;
    long m420 = 0; long m428 = 0; int m430 = 0;
};
static_assert(sizeof(C_bd8480) == 0x440, "");
struct C_e0e4e0 : Resident<0x2a8> {                 // size 0x2b0
    C_e0e4e0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x4001; }
    ~C_e0e4e0() override;
};
static_assert(sizeof(C_e0e4e0) == 0x2b0, "");
struct C_e21880 : Resident<0x2a8> {                 // size 0x2d0
    C_e21880(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x4001; }
    ~C_e21880() override;
    long m2a8 = 0; long m2b0 = 0; int m2b8 = (int)0x3f800000; int m2bc = (int)0xbf800000; char m2c0 = 0; char m2c1 = -1; char _2c2[0x2];
    char m2c4 = 0;
};
static_assert(sizeof(C_e21880) == 0x2d0, "");
}

template std::shared_ptr<Object> createOnly<per::C_345c0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_6cd70>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_6f6e0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_7de70>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_817a0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_92930>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_8f9930>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_a09710>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_a28030>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_a90b00>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_aa8590>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_bd8480>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_e0e4e0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_e21880>(const std::shared_ptr<World>&, const per::Param*);
// family 0x00345c0 _Z10createOnlyIN3per7C_345c0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x006cd70 _Z10createOnlyIN3per7C_6cd70EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x006f6e0 _Z10createOnlyIN3per7C_6f6e0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x007de70 _Z10createOnlyIN3per7C_7de70EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x00817a0 _Z10createOnlyIN3per7C_817a0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x08f9930 _Z10createOnlyIN3per8C_8f9930EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0a09710 _Z10createOnlyIN3per8C_a09710EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0a28030 _Z10createOnlyIN3per8C_a28030EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0a90b00 _Z10createOnlyIN3per8C_a90b00EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0aa8590 _Z10createOnlyIN3per8C_aa8590EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0bd8480 _Z10createOnlyIN3per8C_bd8480EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0e0e4e0 _Z10createOnlyIN3per8C_e0e4e0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0e21880 _Z10createOnlyIN3per8C_e21880EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
