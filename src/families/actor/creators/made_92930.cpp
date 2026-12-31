// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Was in creators_b.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Base_92930 : Resident<0x2a8> {
    Base_92930(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~Base_92930() override;
    char _2a8[0x8]; StepsPart<2> m2b0; HandlePart m380; char _38c[0x4];
};
struct Stage_92930 : Base_92930 {
    Stage_92930(const LevelArg& arg) : Base_92930(arg) {}
    ~Stage_92930() override;
    long m390 = 0; long m398 = 0; long m3a0 = 0; int m3a8 = 0; char _3ac[0x4]; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0;
};
struct Made_92930 : Stage_92930 {
    Made_92930(const LevelArg& arg) : Stage_92930(arg) {}
    ~Made_92930() override;
};
static_assert(sizeof(Made_92930) == 0x3d0, "");
}

template std::shared_ptr<Object> createOnly<per::Made_92930>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0092930 _Z10createOnlyIN3per10Made_92930EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
