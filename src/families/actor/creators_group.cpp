// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Two residents: one keeps eleven lists,
// the other clears its last parts in a function of its own.
// build: lto
#define CREATE_APART           // create() stays a function here
#include "actor/Creator.h"
#include <list>

namespace per {
struct Gathering : Resident<0x2a8> {                            // size 0x3f0, table 0x1b52900, traits 0x81
    Gathering(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }
    ~Gathering() override;
    std::shared_ptr<Thing> m2a8;
    nn::util::Vector3f mLow{1.17549435e-38f, 1.17549435e-38f, 1.17549435e-38f};      // 0x2c0: the smallest and largest float
    nn::util::Vector3f mHigh{3.40282347e+38f, 3.40282347e+38f, 3.40282347e+38f};     // 0x2d0
    std::list<Thing*> mLists[11];                                // 0x2e0
};
static_assert(offsetof(Gathering, mLists) == 0x2e0 && sizeof(Gathering) == 0x3f0, "");
// Numbers and a flag that are cleared together.
template <int N> struct Entry {
    long m[N];
    bool mIsOn;
    void clear() { for (long& x : m) x = 0; mIsOn = false; }
};
struct Cleared : Resident<0x2a8> {                              // size 0x540, table 0x1c12a78, traits 0x1001
    Cleared(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1; reset(); mTraits |= 0x1000; }
    ~Cleared() override;
    void reset() { m530 = 0; m534 = 0; m4c8.clear(); m488.clear(); }
    char _2a8[0x8];
    StepsPart<3> m2b0;
    long m3b0[24] = {}; int m470 = 0; long m478 = 0; int m480 = 0;
    Entry<7> m488;
    Entry<12> m4c8;
    char m530; int m534;
};
static_assert(sizeof(Cleared) == 0x540, "");
}

template std::shared_ptr<Object> createOnly<per::Gathering>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::Cleared>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0043b90 _ZN7FactoryIN3per9GatheringEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per9GatheringEENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
// family 0x0ca9ae0 _ZN7FactoryIN3per7ClearedEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createOnlyIN3per7ClearedEENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
