// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Track { unsigned char mIds[4]; int _4[2]; short _c = 0x7fff; bool _e = false; Track() { for (int& x : _4) x = 0; } };       // guess
struct Made_e0b850 : Resident<0x2a4> {                 // size 0x330
    Made_e0b850(const LevelArg& arg) : Resident<0x2a4>(arg) { for (Track& t : mTracks) for (unsigned char& id : t.mIds) id = 4; m324 = 0; m328 = false; m329 = true; m32a = false; mTraits |= 0x4001; }
    ~Made_e0b850() override;
    Track mTracks[8]; int m324; bool m328, m329, m32a;
};
static_assert(sizeof(Made_e0b850) == 0x330, "");
}

template std::shared_ptr<Object> createOnly<per::Made_e0b850>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0e0b850 _Z10createOnlyIN3per11Made_e0b850EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
