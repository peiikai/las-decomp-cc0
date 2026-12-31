// build: lto ../lib/manager.cpp
// flags: -g
// The constructor of the things in a tree (nodes.cpp, lib/phase.h). Names are guesses.
#define BaseObject NodeObject   // the common base class, under another name: its counts are not those of the other behaviors
#include "lib/behavior.h"
#include "engine/Signal.h"
#include "../lib/base_object.cpp"
#include <vector>

namespace nn { namespace util {
struct alignas(16) Vector3f { long a, b; __attribute__((visibility("default"))) static const Vector3f ConstantOne, ConstantZero; };
struct alignas(16) Quaternion { long a, b; __attribute__((visibility("default"))) static const Quaternion ConstantIdentity; };
} }

struct Pose {
    nn::util::Vector3f mPlace = nn::util::Vector3f::ConstantZero;
    nn::util::Quaternion mTurn = nn::util::Quaternion::ConstantIdentity;
    nn::util::Vector3f mScale = nn::util::Vector3f::ConstantOne;
};
struct PlacedNode : Behavior {                                       // vtable 0x1c31a68
    PlacedNode(const Place& place) : Behavior(place) {}
    ~PlacedNode() override;
    void onActiveChanged() override;
    std::weak_ptr<PlacedNode> mAbove;                                // 0x58
    std::vector<std::shared_ptr<PlacedNode>> mKids;                  // 0x68
    Pose mHere, mWorld;                                              // 0x80, 0xb0
    bool mIsMoved = false;                                           // 0xe0
    engine::Signal<void()> mMoved;                                   // 0xe8
    void* mMore = nullptr;                                           // 0x140
};
// family 0x0fb5670 _ZN10PlacedNodeC2ERKN8Behavior5PlaceE
__attribute__((used)) void construct(void* p, const Behavior::Place& place) { new (p) PlacedNode(place); new (p) Behavior(place); }
__attribute__((used)) void constructBare(void* p, const Behavior::Place& place) { new (p) PlacedNode(place); }
