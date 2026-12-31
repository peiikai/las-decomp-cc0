// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
extern char a_1c02cf0[];
struct CountPart { CountPart() { _4 = 0; _0 = 0; } int _0; short _4; };       // the order of the stores comes from its constructor
struct Made_b9ae00 : Resident<0x2a8> {                 // size 0x5e0
    // Takes the object that the level settings name, if it still exists.
    Made_b9ae00(const LevelArg& arg) : Resident<0x2a8>(arg) {
        mTraits |= 0x1001;
        m550 = arg.settings._1b0.lock();
        if (m550) m5cd = true;
    }
    ~Made_b9ae00() override;
    char _2a8[0x8]; long m2b0 = (long)a_1c02cf0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char _2d8[0x28];
    char m300 = 1; char _301[0xf]; long m310[0x12] = {}; int m3a0 = 0; char _3a4[0xc]; StepsPart<4> m3b0; char _4f0[0x40];
    std::shared_ptr<Thing> m530; LimitPart m540; CountPart m548; std::shared_ptr<Object> m550; std::shared_ptr<Thing> m560, m570, m580, m590, m5a0, m5b0;
    int m5c0 = -1, m5c4 = -1, m5c8 = 0; bool m5cc = false, m5cd = false; int m5d0 = 0; bool m5d4 = false, m5d5 = true;
};
static_assert(sizeof(Made_b9ae00) == 0x5e0, "");
static_assert(offsetof(Made_b9ae00, m530) == 0x530, "");
}

template std::shared_ptr<Object> createOnly<per::Made_b9ae00>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0b9ae00 _Z10createOnlyIN3per11Made_b9ae00EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
