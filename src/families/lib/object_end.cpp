// build: lto manager.cpp base_object.cpp
// The end of behaviors (lib/behavior.h): the ones without members of their own and the ones that only know another object. Names are guesses.
#include "lib/behavior.h"

#define KEEP __attribute__((used))

namespace per {
struct Plain : Behavior { using Behavior::Behavior; ~Plain() override {} };          // 0x3e0d0
struct PlainRef {                                                                    // 0xb7970
    KEEP PlainRef(const Behavior::Place& place) : mObject(new Plain(place)) {}
    std::shared_ptr<Plain> mObject;
};
struct Follower : Behavior {                                                         // 0xc9220
    using Behavior::Behavior;
    ~Follower() override {}
    std::weak_ptr<BaseObject> mTarget;                       // 0x58
};
KEEP void construct(Plain* p, Follower* q, const Behavior::Place& place) { new (p) Plain(place); new (q) Follower(place); }
}

// Matched against the game (one address of each family):
// family 0x003e0d0 _ZN3per5PlainD0Ev
// family 0x00c9220 _ZN3per8FollowerD0Ev
// family 0x003dfc0 _ZN8BehaviorD2Ev
// family 0x00b7970 _ZN3per8PlainRefC2ERKN8Behavior5PlaceE
// family 0x0fab9d0 _ZN10BaseObjectC2ERKNS_5PlaceE
