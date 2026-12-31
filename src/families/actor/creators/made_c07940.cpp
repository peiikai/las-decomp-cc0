// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Was in creators_c.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Made_c07940 : Resident<0x2a8> {                 // size 0x2c0
    Made_c07940(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }
    ~Made_c07940() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(Made_c07940) == 0x2c0, "");
}

template std::shared_ptr<Object> createOnly<per::Made_c07940>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0c07940 _Z10createOnlyIN3per11Made_c07940EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
