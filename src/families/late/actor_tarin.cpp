// Set-up of NpcTarin. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#include "nn/Vector3f.h"
#define USED __attribute__((used))

typedef nn::util::Vector3f Vector3f;
struct __attribute__((visibility("default"))) Units { static const Vector3f cZero, cIdentity, cOne; };       // nn::util::Vector3f::ConstantZero, Quaternion::ConstantIdentity, Vector3f::ConstantOne

namespace field {
TEXT(67, "Npc", "NpcTarin")
struct Pose { std::shared_ptr<void> _0; Vector3f mPlace = Units::cZero, mTurn = Units::cIdentity, mScale = Units::cOne; };
struct Tarin67 : Self<67> {
    std::shared_ptr<Comp<67, Pose>> mPart;                          // 0x2a8
    void setUp();
};
// family 0x0a423a0 _ZN5field7Tarin675setUpEv
USED void Tarin67::setUp() {
    std::shared_ptr<Init<67>> init = addDeferredInit<67>(this, Name("DeferredInit", 12));
    mPart = addHere<67, Comp<67, Pose>>(this, Text<67>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<67>>::end(Place<67>::loading(mPart.get()), Ready<67>{init});
}
}
