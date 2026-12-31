// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Was in creators_c.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Made_84260 : Resident<0x2a8> {                 // size 0x2d0
    Made_84260(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~Made_84260() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; int m2c8 = -1; char m2cc = 0;
};
static_assert(sizeof(Made_84260) == 0x2d0, "");
}

template std::shared_ptr<Object> createOnly<per::Made_84260>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0084260 _Z10createOnlyIN3per10Made_84260EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
