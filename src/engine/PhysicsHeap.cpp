// build: lto
// Small parts of the engine's physics. Names are ours.
#include "engine/Heap.h"

#include <functional>

#define USED __attribute__((used))

namespace engine {
class PhysicsHeap {
public:
    virtual ~PhysicsHeap();
    void finalize();
    nn::mem::StandardAllocator mHeap;   // +0x08
};
// 0x10c1d70 _ZN6engine11PhysicsHeap8finalizeEv
USED void PhysicsHeap::finalize() {
    mHeap.Hash();
    mHeap.Finalize();
}
}  // namespace engine
