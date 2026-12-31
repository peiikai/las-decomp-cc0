// nn::vfx: takes all memory of the system and prepares its parts. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <string.h>
#include "sdk/gfx.h"
#include "sdk/vfx_stripe.h"
namespace nn { namespace lmem { namespace detail { struct HeapHead; } detail::HeapHead* CreateFrameHeap(void* p, size_t size, int option); void* AllocateFromFrameHeap(detail::HeapHead* heap, size_t size, int alignment); void DestroyFrameHeap(detail::HeapHead* heap); } }
namespace nn { namespace vfx { namespace detail {
struct SuperStripeSystem { static void Initialize(Heap* heap, System* system, int bufferCount, int stripeMax); }; struct ConnectionStripeSystem { static void Initialize(Heap* heap, System* system, int bufferCount); };       // 0x11a1330, 0x11accf0
void SetStaticHeap(Heap* heap); void SetDynamicHeap(Heap* heap); size_t GetStaticHeapSize(); void InitializeDelayedFree(int count); void SetReported(bool isReported);        // 0x1193c90, 0x1193d70, 0x1193d60, 0x1193e80, 0x1194050
void InitializeSamplers(gfx::detail::Device* device, Heap* heap); void InitializeRandomTables(); void InitializeCurlNoiseTexture(gfx::detail::Device* device, Heap* heap); size_t GetCurlNoiseTextureSize(); bool InitializeAreaLoop(System* system);        // 0x11af4b0, 0x1199850, 0x11993c0, 0x11996d0, 0x11ac290
void OutputError(const char* format, ...); void* GetCustomShaderDefault();        // 0x1194070, 0x11874d0
void SetCustomShaderStates(DrawArg* arg); bool CalculateNothing(Emitter** arg);        // 0x11874e0, 0x11874d0
inline size_t GetPoolAlignment(gfx::detail::Device* device) { gfx::detail::MemoryPoolInfo info; info.SetDefault(); info.flags = 0x12; return gfx::detail::MemoryPool::GetMemoryAlignment(device, info); }
inline size_t GetPoolSize(gfx::detail::Device* device, size_t size) { gfx::detail::MemoryPoolInfo info; info.SetDefault(); info.flags = 0x12; return util::AlignUp(size, gfx::detail::MemoryPool::GetSizeGranularity(device, info)); }
inline size_t GetConstantAlignment(gfx::detail::Device* device) { gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = 0x10; return gfx::detail::Buffer::GetBufferAlignment(device, info); }
inline Emitter::Emitter() { for (int i = 0; i < 3; ++i) { uniforms[i] = nullptr; } dynamicHeap.total = 0; dynamicHeap.count = 0; }
// 0x11a46c0 _ZN2nn3vfx6detail6System10InitializeEPNS1_4HeapES4_RKNS1_12SystemConfigE
void System::Initialize(Heap* heap, Heap* dynamicHeap, const SystemConfig& config) {
    device = config.device; p68 = config.resourceMax; resourceMax = config.resourceMax + 32; setMax = config.setMax; emitterMax = config.emitterMax; viewCount = config.viewCount; stripeMax = config.stripeMax; superStripeMax = config.superStripeMax; trackedHeap.heap = heap; isDoubleBuffered = config.isDoubleBuffered;
    SetStaticHeap(&trackedHeap); SetDynamicHeap(dynamicHeap);
    GpuBuffer::InitializeArg arg; arg.blockMemory = nullptr; arg.blockMemorySize = 0; arg.memory = nullptr; arg.size = 0; arg.device = device; arg.poolFlags = 0x12; arg.bufferAccess = 0x4c; arg.blockMemorySize = config.emitterMax * (sizeof(GpuBuffer::Block) * 2) + 0x20;
      p16b0 = dynamicHeap->Allocate(arg.blockMemorySize, 128); arg.blockMemory = p16b0; const size_t alignment = GetPoolAlignment(device); arg.size = GetPoolSize(device, config.gpuBufferSize); p16b8 = dynamicHeap->Allocate(arg.size, alignment); arg.memory = static_cast<char*>(p16b8); gpuBuffer.Initialize(arg);
    bufferCount = isDoubleBuffered ? 3 : 2; InitializeSamplers(device, &trackedHeap);
    { const u32 before = static_cast<u32>(GetStaticHeapSize()); InitializeDelayedFree(emitterMax * 2); delayedFreeSize = GetStaticHeapSize() - before; }
    SetReported(config.isReported); isInitialized = true; p33 = true; p34 = true; hasCompute = config.hasCompute; setIndex = 0; emitterIndex = 0; createdSetCount = 0; freeEmitterCount = emitterMax; frame = 0; calculatedGroups = 0; statistics.Clear(); sortedParticleMax = config.sortedParticleMax; isTimeFixed = false;
    memset(firstSet, 0, sizeof(firstSet)); memset(lastSet, 0, sizeof(lastSet)); memset(firstDelayedSet, 0, sizeof(firstDelayedSet)); memset(lastDelayedSet, 0, sizeof(lastDelayedSet)); deletedSets = nullptr; deletedSetCount = 0;
    initializeCallback = nullptr; finalizeCallback = nullptr; emitterDrawCallback = nullptr; emitterCalculateCallback = nullptr; emitterFilter = nullptr; fieldCallback = nullptr; p1308 = nullptr; p1310 = nullptr; memset(p12c8, 0, sizeof(p12c8));
    resourceSize = util::AlignUp(resourceMax * sizeof(ResourceData*), 16); setSize = setMax * sizeof(EmitterSet); deletedSetSize = util::AlignUp(setMax * sizeof(EmitterSet*), 16); emitterSize = emitterMax * sizeof(Emitter); freeEmitterSize = util::AlignUp(emitterMax * sizeof(Emitter*), 16); calculatorSize = 0x60;
    particleSortSize = util::AlignUp(sortedParticleMax * sizeof(SortedParticle), 16) * viewCount; setSortSize = sizeof(SortEntry) * setMax * viewCount; viewSize = viewCount * util::AlignUp(sizeof(RenderView), 16); viewArgSize = viewCount * sizeof(View);
    const size_t total = util::AlignUp(emitterSize + freeEmitterSize + setSize + resourceSize + deletedSetSize + particleSortSize + setSortSize + viewSize + viewArgSize + calculatorSize + 0x100, 16);
    p1208 = trackedHeap.Allocate(total, 0x100); lmem::detail::HeapHead* h = lmem::CreateFrameHeap(p1208, total, 1);
    resourceSize = resourceMax * sizeof(ResourceData*); resources = static_cast<ResourceData**>(lmem::AllocateFromFrameHeap(h, resourceSize, 16)); memset(resources, 0, resourceSize);
    sets = static_cast<EmitterSet*>(lmem::AllocateFromFrameHeap(h, setSize, 16)); memset(sets, 0, setSize); for (int i = 0; i < setMax; ++i) { sets[i].system = this; sets[i].isCreated = false; }
    deletedSets = static_cast<EmitterSet**>(lmem::AllocateFromFrameHeap(h, setMax * sizeof(EmitterSet*), 16));
    const u32 count = bufferCount == 3 ? 3 : 2; emitters = static_cast<Emitter*>(lmem::AllocateFromFrameHeap(h, emitterSize, 16)); memset(emitters, 0, emitterSize);
    { Emitter* e = emitters; const size_t uniformAlignment = GetConstantAlignment(device); const int uniformCount = emitterMax * count; const size_t size = util::AlignUp(sizeof(EmitterDynamicUniforms), uniformAlignment) * uniformCount; if (constantMemory.Initialize(device, &trackedHeap, 0x10, size)) { constantMemory.buffer.GetGpuAddress(&constantMemory.address); } constantSize = size; constantMemory.offset = 0; constantMemory.data = constantMemory.buffer.Map();
      for (int i = 0; i < emitterMax; ++i, ++e) {
          new (e) Emitter(); e->gpuBuffer = &gpuBuffer; e->dynamicMemory = &constantMemory; e->uniforms[0] = static_cast<EmitterDynamicUniforms*>(constantMemory.Allocate(sizeof(EmitterDynamicUniforms))); e->uniforms[1] = static_cast<EmitterDynamicUniforms*>(constantMemory.Allocate(sizeof(EmitterDynamicUniforms)));
          if (isDoubleBuffered) { e->uniforms[2] = static_cast<EmitterDynamicUniforms*>(constantMemory.Allocate(sizeof(EmitterDynamicUniforms))); }
      } }
    constantMemory.buffer.FlushMappedRange(0, constantMemory.size); constantMemory.buffer.Unmap();
    calculator = new (lmem::AllocateFromFrameHeap(h, calculatorSize, 16)) EmitterCalculator(this);
    { const u32 before = static_cast<u32>(GetStaticHeapSize()); InitializeRandomTables(); randomSize = GetStaticHeapSize() - before; } InitializeCurlNoiseTexture(device, &trackedHeap);
    for (int i = 0; i < 17; ++i) { hasCallback[i] = false; callbacks[i].p0 = reinterpret_cast<decltype(callbacks[i].p0)>(CalculateNothing); callbacks[i].setRenderState = reinterpret_cast<decltype(callbacks[i].setRenderState)>(SetCustomShaderStates); }
    size_t stripeSize = trackedHeap.total; StripeSystem::Initialize(&trackedHeap, this, bufferCount, stripeMax); ConnectionStripeSystem::Initialize(&trackedHeap, this, bufferCount); SuperStripeSystem::Initialize(&trackedHeap, this, bufferCount, superStripeMax); stripeSize = trackedHeap.total - stripeSize; InitializeAreaLoop(this);
    views = static_cast<RenderView*>(lmem::AllocateFromFrameHeap(h, viewSize, 16)); viewArgs = static_cast<View*>(lmem::AllocateFromFrameHeap(h, viewArgSize, 16));
    const size_t temporarySize = config.temporarySize, entrySize = setMax * sizeof(SortEntry), particleSize = sortedParticleMax * sizeof(SortedParticle);
    for (int i = 0; i < viewCount; ++i) {
        views[i].setMask = 0xffffffff; views[i].usedDrawPaths = 0; memset(views[i].drawPathMask, 0, sizeof(views[i].drawPathMask)); views[i].kind = 0; new (&views[i].buffer) TemporaryBuffer(); views[i].buffer.Initialize(device, temporarySize, bufferCount); views[i].p7a8 = reinterpret_cast<void*>(-1); views[i].p7b0 = reinterpret_cast<void*>(-1);
        memset(views[i].viewMask, 0, sizeof(views[i].viewMask)); memset(views[i].mask2, 0, sizeof(views[i].mask2)); views[i].shader = nullptr; views[i].state = 6; views[i].entryCount = 0; views[i].entries = static_cast<SortEntry*>(lmem::AllocateFromFrameHeap(h, entrySize, 16)); views[i].sortedParticles = static_cast<SortedParticle*>(lmem::AllocateFromFrameHeap(h, particleSize, 16));
        viewArgs[i].index = i; viewArgs[i].uniforms = reinterpret_cast<const ViewUniforms*>(views[i].matrix); viewArgs[i].mask = 0xffffffff; viewArgs[i].kind = 0; viewArgs[i].memory = &views[i].buffer; viewArgs[i].address = &views[i].address; viewArgs[i].p18 = reinterpret_cast<void*>(-1); viewArgs[i].p20 = reinterpret_cast<void*>(-1); viewArgs[i].p38 = views[i].sortedParticles;
    }
    lmem::DestroyFrameHeap(h); for (int i = 0; i < 8; ++i) { drawPathBit[i] = 0; drawCallback[i] = nullptr; }
    OutputError("\n"); OutputError("System Static     WorkSize : %d \n", trackedHeap.total); OutputError("System Static     AlcCount : %d \n", static_cast<size_t>(trackedHeap.count)); OutputError("  DelayFree       WorkSize : %d \n", delayedFreeSize); OutputError("  Random          WorkSize : %d \n", randomSize); OutputError("  Resource        WorkSize : %d \n", resourceSize);
    OutputError("  EmitterSet      WorkSize : %d ( EmitterSetNum:%d )\n", setSize, setMax); OutputError("  Emitter         WorkSize : %d ( EmitterNum:%d )\n", emitterSize, emitterMax); OutputError("  EmitterCalc     WorkSize : %d \n", calculatorSize); OutputError("  EmitterConstBuf WorkSize : %d \n", constantSize); OutputError("  EmitterSetSort  WorkSize : %d \n", setSortSize);
    OutputError("  ParticleSort    WorkSize : %d \n", particleSortSize); OutputError("  NoiseTexture    WorkSize : %d \n", GetCurlNoiseTextureSize()); OutputError("  TempBuffer      WorkSize : %d \n", temporarySize); OutputError("-------------------------------\n"); OutputError("Stripe            WorkSize : %d \n", stripeSize); OutputError("-------------------------------\n");
}
} } }
