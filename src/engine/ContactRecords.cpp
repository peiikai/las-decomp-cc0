// build: lto
// What the physics keeps of contacts and of shapes that touch each other. Names are ours.
#include "engine/SceneBody.h"

#include <vector>

#define USED __attribute__((used))

namespace nn { namespace lmem {
namespace detail { struct HeapHead; }
void DestroyUnitHeap(detail::HeapHead* heap) noexcept;
}}  // namespace nn::lmem

namespace engine {
class TouchPart;                        // what the last two of a TouchRecord point to: not known
struct TouchRecord {
    std::shared_ptr<PhysicsActor> mActor1, mActor2;
    std::shared_ptr<TouchPart> mPart1, mPart2;
    uint64_t mState;                    // +0x40
};
struct ContactRecord {
    ~ContactRecord();
    std::shared_ptr<const PhysicsActor> mActor1, mActor2;
    std::shared_ptr<const TouchPart> mPart1;
    std::shared_ptr<const PhysicsShape> mPart2;
    uint64_t mState;                    // +0x40
    std::vector<float> mPoints;  // +0x48
};
struct FreePhysics { void operator()(void* object) const { gPhysicsHeap.Free(object); } };
class ContactRecords {
public:
    virtual ~ContactRecords();
    std::unique_ptr<void, FreePhysics> mMemory;     // +0x08
    std::vector<ContactRecord> mContacts;           // +0x10
    std::vector<TouchRecord> mTouches;              // +0x28
    char _40[0x90];
    nn::lmem::detail::HeapHead* mHeap;              // +0xd0
};
// 0x10ca950 _ZN6engine13ContactRecordD2Ev
__attribute__((noinline)) ContactRecord::~ContactRecord() {}
// 0x10ca8a0 _ZNSt3__113__vector_baseIN6engine13ContactRecordENS_9allocatorIS2_EEED2Ev
// 0x10ca610 _ZNSt3__113__vector_baseIN6engine11TouchRecordENS_9allocatorIS2_EEED2Ev
// OPEN 0x10ccaa0 _ZN6engine14ContactRecordsD2Ev: the last call returns directly in ours
USED ContactRecords::~ContactRecords() { nn::lmem::DestroyUnitHeap(mHeap); }
}  // namespace engine
