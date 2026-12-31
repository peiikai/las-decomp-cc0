// build: lto ../lib/manager.cpp ../lib/base_object.cpp
// A part that is told when one bone of the model has been placed. Names are guesses.
#include "lib/behavior.h"
#define KEEP __attribute__((used))

namespace per {
struct Boned;
struct ModelBehavior : Behavior {                            // vtable 0x1b5ac48: a part that knows the model
    ModelBehavior(const Place& place);
    bool disconnect(int bone, int id);                       // 0x104a400
    std::weak_ptr<Boned> mModel;                             // 0x58
};
struct BonePart : ModelBehavior {                            // vtable 0x1c491d0
    BonePart(const Place& place);
    ~BonePart() override;
    int mBone, mCall;                                        // 0x68
};
struct Plain : Behavior { using Behavior::Behavior; };
KEEP void construct(Plain* p, const Behavior::Place& place) { new (p) Plain(place); }      // brings in the table of the base class
KEEP BonePart::~BonePart() { disconnect(mBone, mCall); }
}
// family 0x104a540 _ZN3per8BonePartD2Ev
