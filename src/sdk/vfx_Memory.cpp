// nn::vfx: memory and messages of the library. In this build the messages do nothing. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <string.h>
#include "sdk/base.h"
namespace nn { namespace vfx { namespace detail {
struct Heap { virtual ~Heap(); virtual void* Allocate(size_t size, size_t alignment); virtual void Free(void* p); };
extern Heap *g_StaticHeap, *g_DynamicHeap; extern size_t g_StaticHeapSize; extern void** g_DelayedFreeList; extern int g_DelayedFreeCount, g_DelayedFreeMax;
void Warning(const char* format, ...); void Log(const char* format, ...); void OutputError(const char* format, ...); void* AllocateDynamic(size_t size, size_t alignment, size_t unit); void InitializeDelayedFree(int count);
inline void* AllocateStatic(size_t size, size_t alignment) { const size_t aligned = (size + 31) & ~static_cast<size_t>(31); void* p = g_StaticHeap->Allocate(aligned, alignment); g_StaticHeapSize += aligned; return p; }
// 0x1193ca0 _ZN2nn3vfx6detail3LogEPKcz
void Log(const char* format, ...) {}
// 0x1193dd0 _ZN2nn3vfx6detail7WarningEPKcz
void Warning(const char* format, ...) {}
// 0x1194070 _ZN2nn3vfx6detail11OutputErrorEPKcz
void OutputError(const char* format, ...) {}
// 0x1193e80 _ZN2nn3vfx6detail21InitializeDelayedFreeEi
void InitializeDelayedFree(int count) {
    Heap* heap = g_StaticHeap; g_DelayedFreeMax = count; const size_t size = (count * sizeof(void*) + 31) & ~static_cast<size_t>(31); void* p = heap->Allocate(size, 128); g_StaticHeapSize += size; g_DelayedFreeList = static_cast<void**>(p); memset(g_DelayedFreeList, 0, g_DelayedFreeMax * sizeof(void*)); g_DelayedFreeCount = 0;
}
// 0x1193d90 _ZN2nn3vfx6detail15AllocateDynamicEmmm
void* AllocateDynamic(size_t size, size_t alignment, size_t unit) { const size_t aligned = (size + unit - 1) & ~(unit - 1); return g_DynamicHeap->Allocate(aligned, alignment); }
} } }
