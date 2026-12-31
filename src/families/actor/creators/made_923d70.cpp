// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Was in creators_c.cpp.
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
struct PlaceTaker;                                              // guess: whoever takes one of the 24 places
struct Slot { std::shared_ptr<PlaceTaker> mVisitor; nn::util::Vector3f mPosition; void clear() { mVisitor.reset(); mPosition = nn::util::Vector3f::ConstantZero; } };       // guess
struct Made_923d70 : Stage, Listener {                 // size 0xa80
    Made_923d70(const LevelArg& arg) : Stage(arg), m310() { for (int i = 0; i < 24; i++) m310[i].clear(); mTraits |= 0x805; }
    ~Made_923d70() override;
    long m2b0[12] = {}; Slot m310[24]; StepsPart<15> m610; nn::util::Vector3f m9b0 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m9c0 = nn::util::Vector3f::ConstantZero; std::vector<Thing*> m9d0, m9e8; float ma00 = 1.0f; char _a04[0x4]; std::shared_ptr<Thing> ma08; char _a18[0x8];
    Axes ma20 = g_1cc6e10; long ma50 = 0; long ma58 = 0; long ma60 = 0; char ma68[0xe] = {}; char _a76[0x2]; LimitPart ma78;
};
static_assert(sizeof(Made_923d70) == 0xa80, "");
}

template std::shared_ptr<Object> createOnly<per::Made_923d70>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0923d70 _Z10createOnlyIN3per11Made_923d70EENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
