// build: lto
// The base of the counted objects of the graphics side.
#include "engine/UniformBlock.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0fe2910 _ZN6engine9GpuObject7releaseEv
USED void GpuObject::release() {
    if (__atomic_fetch_sub(&mReferences, 1, __ATOMIC_ACQ_REL) <= 1) destroy();
}

}  // namespace engine
