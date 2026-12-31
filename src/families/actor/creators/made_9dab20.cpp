// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Was in creators_c.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Made_9dab20 : Resident<0x2a8> {                 // size 0x2c0
    Made_9dab20(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x801; }
    ~Made_9dab20() override;
    long m2a8 = 0; long m2b0 = 0;
};
static_assert(sizeof(Made_9dab20) == 0x2c0, "");
}

template std::shared_ptr<Object> createOnly<per::Made_9dab20>(const std::shared_ptr<World>&, const per::Param*);
// family 0x09dab20 _Z10createOnlyIN3per11Made_9dab20EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
