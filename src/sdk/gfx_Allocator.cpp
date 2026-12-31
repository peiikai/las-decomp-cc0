// nn::gfx: allocators for shader memory and for descriptor slots, both on nn::mem::NumberLineAllocator, and the table of shader compiler functions. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/base.h"
#include <stddef.h>
namespace nn {
namespace mem {
class NumberLineAllocator {
public:
    void Initialize(void* (*allocate)(size_t, void*), void* allocateData, void (*free)(void*, void*), void* freeData, bool isMultiThreaded); void AddRange(int first, int count); bool Allocate(int* out, int count, int alignment); bool Allocate(int* out, int count);
    u64 data[8];
};
}
namespace gfx { namespace util {
typedef void* (*AllocateFunction)(size_t size, void* data); typedef void (*FreeFunction)(void* p, void* data);
class MemoryPoolAllocator {
public:
    void Initialize(AllocateFunction allocate, void* allocateData, FreeFunction free, void* freeData, void* pool, ptrdiff_t base, size_t size, void* extra, bool isMultiThreaded); ptrdiff_t Allocate(size_t size, size_t alignment);
private:
    enum { Unit = 0x100 }; mem::NumberLineAllocator allocator; void* pool; ptrdiff_t base; size_t size; void* extra; bool isInitialized;       // 0, 0x40, 0x48, 0x50, 0x58, 0x60
};
class DescriptorPoolAllocator {
public:
    void Initialize(AllocateFunction allocate, void* allocateData, FreeFunction free, void* freeData, void* pool, int base, int count, bool isMultiThreaded); int Allocate(int count);
private:
    mem::NumberLineAllocator allocator; void* pool; int base, count; bool isInitialized;       // 0, 0x40, 0x48, 0x4c, 0x50
};
// 0x11487f0 _ZN2nn3gfx4util19MemoryPoolAllocator10InitializeEPFPvmS3_ES3_PFvS3_S3_ES3_S3_lmS3_b
void MemoryPoolAllocator::Initialize(AllocateFunction allocate, void* allocateData, FreeFunction free, void* freeData, void* pool, ptrdiff_t base, size_t size, void* extra, bool isMultiThreaded) {
    this->pool = pool; this->base = base; this->size = size; this->extra = extra; const size_t count = size / Unit; allocator.Initialize(allocate, allocateData, free, freeData, isMultiThreaded); if (count > 0) { allocator.AddRange(0, static_cast<int>(count)); } isInitialized = true;
}
// 0x1148880 _ZN2nn3gfx4util19MemoryPoolAllocator8AllocateEmm
ptrdiff_t MemoryPoolAllocator::Allocate(size_t size, size_t alignment) {
    const int count = static_cast<int>((size + Unit - 1) / Unit); int first;
    if (alignment >= Unit * 2) { if (!allocator.Allocate(&first, count, static_cast<int>(alignment / Unit))) { return -1; } } else if (!allocator.Allocate(&first, count)) { return -1; }
    return base + static_cast<ptrdiff_t>(first) * Unit;
}
// 0x1148960 _ZN2nn3gfx4util23DescriptorPoolAllocator10InitializeEPFPvmS3_ES3_PFvS3_S3_ES3_S3_iib
void DescriptorPoolAllocator::Initialize(AllocateFunction allocate, void* allocateData, FreeFunction free, void* freeData, void* pool, int base, int count, bool isMultiThreaded) {
    this->pool = pool; this->base = base; this->count = count; allocator.Initialize(allocate, allocateData, free, freeData, isMultiThreaded); allocator.AddRange(0, count); isInitialized = true;
}
// 0x11489e0 _ZN2nn3gfx4util23DescriptorPoolAllocator8AllocateEi
int DescriptorPoolAllocator::Allocate(int count) { int first; if (!allocator.Allocate(&first, count)) { return -1; } return base + first; }
}
struct ShaderCompiler { void* functions[8]; bool Initialize(); };
void* GetCompilePreSpecialized(); void* GetCompileSpecialized(); void* GetInitialize(); void* GetFinalize(); void* GetCompile(); void* GetVersion(); void* GetSetAllocator(); void* GetDefaultOptions();       // 0x1148730 to 0x11487a0
// 0x1148640 _ZN2nn3gfx14ShaderCompiler10InitializeEv
bool ShaderCompiler::Initialize() {
    functions[0] = GetCompilePreSpecialized(); functions[1] = GetCompileSpecialized(); functions[2] = GetInitialize(); functions[3] = GetFinalize(); functions[4] = GetCompile(); functions[5] = GetVersion(); functions[6] = GetSetAllocator(); functions[7] = GetDefaultOptions();
    return functions[0] && functions[1] && functions[2] && functions[3] && functions[4] && functions[5] && functions[6] && functions[7];
}
} }
