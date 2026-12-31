// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Was in creators_a.cpp.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Axes { nn::util::Vector3f mX, mY, mZ; };             // guess: a rotation
extern const Axes g_1cc6e10;                                 // set when the program starts: probably no rotation
struct Stage : Resident<0x2a8> {                           // 47 virtual functions in all, found by the place of the second table
    Stage(const LevelArg& arg) : Resident<0x2a8>(arg) {}
    ~Stage() override;
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46();
};
struct Listener { virtual ~Listener(); };                      // guess: a second base class without members
struct Made_9e0b60 : Stage, Listener {                 // size 0x700
    Made_9e0b60(const LevelArg& arg) : Stage(arg) { mTraits |= 0x805; }
    ~Made_9e0b60() override;
    long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0;
    char _2e8[0x8]; StepsPart<14> m2f0; nn::util::Vector3f m660 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m670 = nn::util::Vector3f::ConstantZero; Axes m680 = g_1cc6e10; long m6b0 = 0;
    long m6b8 = 0; long m6c0 = 0; char m6c8[0xe] = {}; char _6d6[0x2]; long m6d8 = 0; int m6e0 = 0; char _6e4[0x4]; std::shared_ptr<Thing> m6e8;
};
static_assert(sizeof(Made_9e0b60) == 0x700, "");
}

template std::shared_ptr<Object> createOnly<per::Made_9e0b60>(const std::shared_ptr<World>&, const per::Param*);
// family 0x09e0b60 _Z10createOnlyIN3per11Made_9e0b60EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
