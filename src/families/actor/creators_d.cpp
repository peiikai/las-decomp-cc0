// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by tools/gen_creators.py.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define CREATE_APART           // create() stays a function here
#include "actor/Creator.h"

namespace per {
struct C_8fcb90 : Resident<0x2a8> {                 // size 0x390
    C_8fcb90(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x400; }
    ~C_8fcb90() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    long m2e8 = 0; long m2f0 = 0; long m2f8 = 0; long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0;
    long m328 = 0; long m330 = 0; long m338 = 0; long m340 = 0; long m348 = 0; long m350 = 0; long m358 = 0; long m360 = 0;
    long m368 = 0; long m370 = 0; long m378 = 0; char m380[0xd] = {};
};
static_assert(sizeof(C_8fcb90) == 0x390, "");
struct C_a0cb80 : Resident<0x2a8> {                 // size 0x500
    C_a0cb80(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~C_a0cb80() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char m2d8 = 0; char _2d9[0x7];
    StepsPart<8> m2e0;
};
static_assert(sizeof(C_a0cb80) == 0x500, "");
struct C_b02c70 : Resident<0x2a8> {                 // size 0x3d0
    C_b02c70(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1000; }
    ~C_b02c70() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    char _2e8[0x8]; StepsPart<2> m2f0; int m3c0 = (int)0xbf800000; short m3c4 = 0; short m3c6 = -1; int m3c8 = 0; char m3cc = 0;
};
static_assert(sizeof(C_b02c70) == 0x3d0, "");
struct C_b0efe0 : Resident<0x2a8> {                 // size 0x420
    C_b0efe0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_b0efe0() override;
    char _2a8[0x8]; StepsPart<3> m2b0; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0;
    long m3e0 = 0; long m3e8 = 0; long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; char m410 = 3;
};
static_assert(sizeof(C_b0efe0) == 0x420, "");
struct C_b16340 : Resident<0x2a8> {                 // size 0x420
    C_b16340(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_b16340() override;
    char _2a8[0x8]; StepsPart<3> m2b0; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0;
    long m3e0 = 0; long m3e8 = 0; long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; char m410 = 3;
};
static_assert(sizeof(C_b16340) == 0x420, "");
struct C_b83c50 : Resident<0x2a8> {                 // size 0x4f0
    C_b83c50(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_b83c50() override;
    char _2a8[0x8]; StepsPart<5> m2b0; int m420 = (int)0xbf800000; short m424 = 0; short m426 = -1; long m428 = 0; long m430 = 0;
    long m438 = 0; long m440 = 0; long m448 = 0; long m450 = 0; long m458 = 0; long m460 = 0; long m468 = 0; long m470 = 0;
    long m478 = 0; long m480 = 0; long m488 = 0; long m490 = 0; long m498 = 0; long m4a0 = 0; long m4a8 = 0; long m4b0 = 0;
    int m4b8 = 0; char _4bc[0x4]; long m4c0 = 0; long m4c8 = 0; long m4d0 = 0; long m4d8 = 0; long m4e0 = 0; long m4e8 = 0;
};
static_assert(sizeof(C_b83c50) == 0x4f0, "");
struct C_c43f90 : Resident<0x2a8> {                 // size 0x4f0
    C_c43f90(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_c43f90() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    long m2e8 = 0; long m2f0 = 0; long m2f8 = 0; long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0;
    char _328[0x8]; StepsPart<5> m330; short m4a0 = 0; char m4a2 = 0; char _4a3[0x5]; long m4a8 = 0; long m4b0 = 0; long m4b8 = 0;
    long m4c0 = 0; long m4c8 = 0; long m4d0 = 0; long m4d8 = 0; int m4e0 = 0; int m4e4 = -1; char m4e8 = 0; char m4e9 = 1;
};
static_assert(sizeof(C_c43f90) == 0x4f0, "");
struct C_c63fd0 : Resident<0x2a8> {                 // size 0x2c0
    C_c63fd0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~C_c63fd0() override;
    long m2a8 = 0; long m2b0 = 0; int m2b8 = 0;
};
static_assert(sizeof(C_c63fd0) == 0x2c0, "");
struct C_c7ba20 : Resident<0x2a8> {                 // size 0x470
    C_c7ba20(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1000; }
    ~C_c7ba20() override;
    char _2a8[0x8]; StepsPart<4> m2b0; long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0;
    char _420[0x10]; int m430 = 0; short m434 = 0; char m436 = 4; char _437[0x1]; long m438 = 0; int m440 = -1; char _444[0x4];
    short m448 = 0; char _44a[0x2]; int m44c = 0; char m450 = 0; char _451[0x3]; int m454 = 0; int m458 = 0; char m45c = 0;
    char m45d = 2; char _45e[0x2]; int m460 = 0;
};
static_assert(sizeof(C_c7ba20) == 0x470, "");
}

template std::shared_ptr<Object> createOnly<per::C_8fcb90>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_a0cb80>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_b02c70>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_b0efe0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_b16340>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_b83c50>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_c43f90>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_c63fd0>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::C_c7ba20>(const std::shared_ptr<World>&, const per::Param*);
// family 0x08fcb90 _ZN7FactoryIN3per8C_8fcb90EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_8fcb90EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0a0cb80 _ZN7FactoryIN3per8C_a0cb80EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_a0cb80EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0b02c70 _ZN7FactoryIN3per8C_b02c70EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_b02c70EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0b0efe0 _ZN7FactoryIN3per8C_b0efe0EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_b0efe0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0b16340 _ZN7FactoryIN3per8C_b16340EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_b16340EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0b83c50 _ZN7FactoryIN3per8C_b83c50EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_b83c50EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0c43f90 _ZN7FactoryIN3per8C_c43f90EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_c43f90EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0c63fd0 _ZN7FactoryIN3per8C_c63fd0EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_c63fd0EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0c7ba20 _ZN7FactoryIN3per8C_c7ba20EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per8C_c7ba20EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
