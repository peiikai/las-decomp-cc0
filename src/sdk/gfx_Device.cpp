// nn::gfx: device, queue, swap chain, fence and loaded shaders. Names after nn::gfx as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/nvn.h"
namespace nn { namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); } namespace vi { class Layer; int GetNativeWindow(void** out, Layer* layer); } }
#ifndef NN_UNEXPECTED_DEFAULT
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
#endif
typedef void (*Function)(); typedef Function (*GetFunction)(const void* device, const char* name);
extern "C" GetFunction nvnBootstrapLoader(const char* name);
extern "C" int glslcCompileSpecialized();
namespace nn { namespace gfx {
struct SwapChainInfo { u8 bufferCount; int format, width, height; u64 p10; vi::Layer* layer; };       // 0, 4, 8, 0xc, 0x18
namespace detail {
void LoadDriverFunctions(const void* device, GetFunction getFunction);       // 0x11406c0
struct DeviceImpl { NVNdevice* device; u64 storage[0x600]; u8 state; u8 isShared : 1; u32 feature; void Initialize(); };       // 0, 8, 0x3008, 0x3009, 0x300c
void CheckDevice(); void SetDriverVersion(int major, int minor); u32 GetDeviceFeature(NVNdevice* device);       // 0x113ff20, 0x1143f50, 0x11441a0
struct Fence { u8 state, flags; NVNsync* sync; NVNsync storage; int Wait(u64 timeout) const; };       // 0, 8, 0x10
struct CommandBufferData { u64 data[0x18]; NVNcommandHandle handle; };       // 0xc0
class SwapChain;
struct Queue { DeviceImpl* device; NVNqueue* queue; void Submit(const CommandBufferData* commands, Fence* fence); void Present(SwapChain* swapChain, int interval); };
int GetFirstTexture();       // 0x11485e0
void ToTextureInfo(TextureInfo* out, const SwapChainInfo& info);       // 0x1144160
struct TargetViewInfoData { u8 dimension; u16 mipLevel; int format, arrayStart, arrayLength; u64 p10; const Texture* texture; u64 p20[2]; }; struct TargetViewInfo : TargetViewInfoData { TargetViewInfo() : TargetViewInfoData() {} void SetDefault() { dimension = 1; mipLevel = 0; arrayStart = 0; arrayLength = 1; } };
struct TargetView { u64 data[9]; void Initialize(DeviceImpl* device, const TargetViewInfo& info); };       // 0x1147af0
size_t GetTextureAlignment(DeviceImpl* device, const TextureInfo& info); size_t GetTextureSize(DeviceImpl* device, const TextureInfo& info);       // 0x1147590, 0x1147640
struct TextureImpl { u64 state; NVNtexture* texture; u64 rest[25]; void Initialize(DeviceImpl* device, const TextureInfo& info, MemoryPool* pool, ptrdiff_t offset, size_t size); };       // 0x1147740
class SwapChain {
public:
    static size_t GetAlignment(DeviceImpl* device, const SwapChainInfo& info); void Initialize(DeviceImpl* device, const SwapChainInfo& info, MemoryPool* pool, ptrdiff_t offset, size_t size); int GetViews(TargetView** out, int count); int GetTextures(TextureImpl** out, int count);
    void Acquire(Queue* queue) {
        int index = -1; { NVNsync sync; NVNdevice* d = queue->device->device; NVNqueue* q = queue->queue; NVNwindow* window = this->window; nvnSyncInitialize(&sync, d); nvnWindowAcquireTexture(window, &sync, &index); nvnQueueWaitSync(q, &sync); nvnSyncFinalize(&sync); } current = index;
    }
    DeviceImpl* device; NVNwindow* window; u64 storage[0x30]; u8 state, isWaiting : 1, isManual : 1; int current, count; TextureImpl textures[4]; TargetView views[4];       // 0, 8, 0x10, 0x190, 0x191, 0x194, 0x198, 0x1a0, 0x500
};
// 0x1144b30 _ZN2nn3gfx6detail5Queue6SubmitEPKNS1_17CommandBufferDataEPNS1_5FenceE
void Queue::Submit(const CommandBufferData* commands, Fence* fence) { nvnQueueSubmitCommands(queue, 1, &commands->handle); if (fence) { fence->sync = &fence->storage; nvnQueueFenceSync(queue, fence->sync, 0, 1); } }
// 0x1144bc0 _ZN2nn3gfx6detail5Queue7PresentEPNS1_9SwapChainEi
void Queue::Present(SwapChain* swapChain, int interval) {
    if (nvnWindowGetPresentInterval(swapChain->window) != interval) { nvnWindowSetPresentInterval(swapChain->window, interval); }
    if (swapChain->isWaiting && !swapChain->isManual) { swapChain->isWaiting = false; swapChain->Acquire(this); }
    nvnQueuePresentTexture(queue, swapChain->window, swapChain->current); if (!swapChain->isManual) { swapChain->Acquire(this); }
}
// 0x1146e60 _ZN2nn3gfx6detail9SwapChain12GetAlignmentEPNS1_10DeviceImplERKNS0_13SwapChainInfoE
size_t SwapChain::GetAlignment(DeviceImpl* device, const SwapChainInfo& info) { TextureInfo textureInfo; ToTextureInfo(&textureInfo, info); return GetTextureAlignment(device, textureInfo); }
// 0x1146f80 _ZN2nn3gfx6detail9SwapChain10InitializeEPNS1_10DeviceImplERKNS0_13SwapChainInfoEPNS1_10MemoryPoolElm
void SwapChain::Initialize(DeviceImpl* device, const SwapChainInfo& info, MemoryPool* pool, ptrdiff_t offset, size_t) {
    this->device = device; count = info.bufferCount; current = info.bufferCount > 1 ? GetFirstTexture() : 0; isWaiting = true;
    NVNtexture* list[4]; TextureInfo textureInfo; ToTextureInfo(&textureInfo, info); const size_t alignment = GetTextureAlignment(device, textureInfo); const size_t size = util::AlignUp(GetTextureSize(device, textureInfo), alignment);
    for (int i = 0; i < info.bufferCount; ++i) {
        textures[i].Initialize(device, textureInfo, pool, offset, size); list[i] = textures[i].texture; TargetViewInfo viewInfo; viewInfo.dimension = 1; viewInfo.mipLevel = 0; viewInfo.format = info.format; viewInfo.arrayStart = 0; viewInfo.arrayLength = 1; viewInfo.texture = reinterpret_cast<const Texture*>(&textures[i]); views[i].Initialize(device, viewInfo); offset += size;
    }
    window = reinterpret_cast<NVNwindow*>(storage); void* native = nullptr; vi::GetNativeWindow(&native, info.layer); NVNwindowBuilder builder; nvnWindowBuilderSetDevice(&builder, device->device); nvnWindowBuilderSetDefaults(&builder); nvnWindowBuilderSetNativeWindow(&builder, native); nvnWindowBuilderSetTextures(&builder, info.bufferCount, list); nvnWindowBuilderSetPresentInterval(&builder, 1);
    nvnWindowInitialize(window, &builder); state = 1;
}
// 0x1147240 _ZN2nn3gfx6detail9SwapChain8GetViewsEPPNS1_10TargetViewEi
int SwapChain::GetViews(TargetView** out, int count) { int n = this->count; if (out) { n = n < count ? n : count; for (int i = 0; i < n; ++i) { out[i] = &views[i]; } } return n; }
// 0x11472e0 _ZN2nn3gfx6detail9SwapChain11GetTexturesEPPNS1_11TextureImplEi
int SwapChain::GetTextures(TextureImpl** out, int count) { int n = this->count; if (out) { n = n < count ? n : count; for (int i = 0; i < n; ++i) { out[i] = &textures[i]; } } return n; }
// 0x11474a0 _ZNK2nn3gfx6detail5Fence4WaitEm
int Fence::Wait(u64 timeout) const { switch (nvnSyncWait(sync, timeout)) { case 0: return 0; case 1: return 0; case 2: return 1; default: NN_UNEXPECTED_DEFAULT; } }
// 0x11484d0 _ZN2nn3gfx6detail10DeviceImpl10InitializeEv
void DeviceImpl::Initialize() {
    CheckDevice(); GetFunction getFunction = nvnBootstrapLoader("nvnDeviceGetProcAddress"); LoadDriverFunctions(nullptr, getFunction); SetDriverVersion(0x35, 0x138); NVNdeviceBuilder builder; nvnDeviceBuilderSetDefaults(&builder); nvnDeviceBuilderSetFlags(&builder, 0);
    device = reinterpret_cast<NVNdevice*>(storage); nvnDeviceInitialize(device, &builder); LoadDriverFunctions(device, getFunction); feature = GetDeviceFeature(device); isShared = false; state = 1;
}
// 0x11441a0 _ZN2nn3gfx6detail16GetDeviceFeatureEP9NVNdevice
u32 GetDeviceFeature(NVNdevice* device) {
    u32 feature = 0; int value;
#define F(what, bit) GetInteger(device, what, &value); if (value != 0) { feature |= 1u << bit; } else { feature &= ~(1u << bit); }
    F(0x28, 0) F(0x29, 1) F(0x2a, 2) F(0x32, 3) F(0x3b, 4) F(0x42, 5) F(0x43, 6) F(0x44, 7) F(0x45, 8) F(0x47, 9) F(0x48, 10) F(0x49, 11) F(0x4a, 12) F(0x4b, 13) F(0x4c, 14) F(0x57, 15) F(0x5a, 16)
#undef F
    return feature;
}
// 0x11440f0 _ZN2nn3gfx6detail14GetShaderStageEi
int GetShaderStage(int stages) { static const int bits[6] = { 0, 3, 4, 2, 1, 5 };int out = 0; for (int i = 0; i < 6; ++i) { out |= (stages >> i & 1) << bits[i]; } return out; }
}
struct ShaderCode { u64 address, p8; intptr_t data; }; ShaderCode* GetShaderCode(ResShaderProgram* program, u32 stage);       // 0x1144f80
struct ShaderMemory { detail::MemoryPoolInfo info; detail::MemoryPool* ownPool; u64 p28; detail::MemoryPool* pool; };       // 0, 0x20, 0x30
struct ResShaderContainerData { u64 header[2]; u32 p10; u8 isLoaded; u32 p18; int count; ResShaderVariation* variations; ShaderMemory* memory; void Initialize(detail::Device* device, detail::MemoryPool* pool, ptrdiff_t offset); void Finalize(detail::Device* device); };       // 0x14, 0x1c, 0x20, 0x28
// 0x1144d70 _ZN2nn3gfx22ResShaderContainerData10InitializeEPNS0_6detail6DeviceEPNS2_10MemoryPoolEl
void ResShaderContainerData::Initialize(detail::Device* device, detail::MemoryPool* pool, ptrdiff_t offset) {
    ShaderMemory* memory = this->memory; u64 address;
    if (pool) { memory->pool = pool; const intptr_t base = reinterpret_cast<intptr_t>(memory->info.memory); const u64 start = nvnMemoryPoolGetBufferAddress(*reinterpret_cast<NVNmemoryPool**>(pool)); address = offset - reinterpret_cast<intptr_t>(this) + base + start; }
    else { detail::MemoryPool* own = memory->ownPool; own->Initialize(device, memory->info); memory->pool = own; address = nvnMemoryPoolGetBufferAddress(*reinterpret_cast<NVNmemoryPool**>(own)); }
    for (int i = 0, n = count; i < n; ++i) { ResShaderProgram* program = variations[i].GetResShaderProgram(0); if (program) { for (int k = 0; k < 6; ++k) { if (ShaderCode* code = GetShaderCode(program, k)) { code->address = address - reinterpret_cast<intptr_t>(memory->info.memory) + code->data; } } } }
    isLoaded = 0;
}
// 0x1144f30 _ZN2nn3gfx22ResShaderContainerData8FinalizeEPNS0_6detail6DeviceE
void ResShaderContainerData::Finalize(detail::Device* device) { ShaderMemory* memory = this->memory; if (memory->pool == memory->ownPool) { memory->pool->Finalize(device); } memory->pool = nullptr; }
} }
