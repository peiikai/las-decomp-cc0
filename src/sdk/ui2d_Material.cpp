// nn::ui2d::Material: the shader, the blend state and the constants of a material. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d_Material.h"
#include "sdk/gfx_State.h"
extern "C" char* strcpy(char* to, const char* from);
namespace nn { namespace gfx { namespace detail { struct BlendState : BlendStateData { ~BlendState(); void* GetMemory() const; void Finalize(gfx::Device* device); }; } } }      // 0x1146460, 0x1146480, 0x11466a0
extern void (*pfnc_nvnCommandBufferSetAlphaRef)(NVNcommandBuffer* commands, float reference);     // 0x1c95508; not in nvn.h, gfx_Driver.cpp declares all others by itself
extern void (*pfnc_nvnColorStateSetAlphaTest)(void* state, int function);                       // 0x1c951b0
namespace nn { namespace ui2d {
namespace vg { size_t GetAlignedSize(gfx::Device* device, int access, size_t size); }        // 0x1174910
int CountFolders(const char* path); const char* GetFileName(const char* path);              // 0x1174d70, 0x1174cf0
struct VariationTable { static int Find(const VariationTable* table, int kind, size_t keyLength, const void* key); };
inline size_t GetVertexSize(const ShaderExtra* extra) { return extra != nullptr ? 0x230 + static_cast<size_t>(extra->vertexSize) : 0x230; }
inline size_t GetPixelSize(const Material* m) {
    const MaterialBits& bits = m->GetBits(); if (bits.detailed) { return 0xe0; } if (bits.combiner) { return 0x220; } return m->extra != nullptr ? 0x90 + static_cast<size_t>(m->extra->pixelSize) : 0x90;
}
// 0x1160830 _ZN2nn4ui2d8Material16InitializeShaderEPNS_3gfx6DeviceERKNS0_11BuildArgSetEPKNS0_11BuildResSetE
void Material::InitializeShader(gfx::Device* device, const BuildArgSet& args, const BuildResSet* resources) {
    shader = nullptr; shaderVariation = 0; bits48 = 0xe; if (AcquireUserShader(device, args, resources)) { return; } if (AcquireDetailedShader(device, resources)) { return; }
    u32 key[32]; size_t length; if (GetShaderKey(&length, key, args)) { return; }
    const size_t n = length; shader = static_cast<const ShaderInfo*>(resources->layout->AcquireShader(device, 0x4d524f4e, n, key)); const int found = VariationTable::Find(shader->variations, 0x4d524f4e, n, key); bits48 = 0xf; shaderVariation = found;
}
// 0x1160900 _ZNK2nn4ui2d8Material14CountConstantsEPmPNS_3gfx6DeviceE
void Material::CountConstants(size_t* size, gfx::Device* device) const {
    if (size == nullptr) { return; }
    *size += vg::GetAlignedSize(device, 0x10, GetVertexSize(extra)); *size += vg::GetAlignedSize(device, 0x10, GetPixelSize(this)); if (extra != nullptr && extra->geometrySize != 0) { *size += vg::GetAlignedSize(device, 0x10, extra->geometrySize); }
}
// 0x1160b30 _ZNK2nn4ui2d8Material17SetCaptureTextureEPNS0_10TextureMapEPKNS0_11BuildResSetERKNS0_11BuildArgSetEPKc
CaptureTexture* Material::SetCaptureTexture(TextureMap* map, const BuildResSet* resources, const BuildArgSet& args, const char* name) const {
    const BuildResSet* own = args.ownResources; const int top = args.renderTargets->GetTop(); const char* file = GetFileName(name); int depth;
    if (own != resources) { depth = args.overrideDepth + CountFolders(name); } else { depth = top; }
    RenderTargetTextureLifetime* entry = args.renderTargets->At(depth); CaptureTexture* texture = entry->FindCaptureTexture(file); if (texture == nullptr) { texture = entry->AddCaptureTexture(file); map->isOwned = 1; } map->depth = top - depth; return texture;
}
inline const MaterialBits& GetUsed(const Material& m) { return reinterpret_cast<const MaterialBits*>(&m.colors + 1)[1]; }
struct ResTextureMap { int GetWrapS() const { return s & 3; } int GetWrapT() const { return t & 3; } int GetMinFilter() const { return s >> 2 & 3; } int GetMagFilter() const { return t >> 2 & 3; } u16 index; u8 s, t; }; struct ResVectorParameter { float time; u8 clearColor[4]; u32 rest[2]; }; struct ResTextureNames { u32 kind, size; u16 count, padding; const char* GetName(int i) const { const u32* offsets = reinterpret_cast<const u32*>(this + 1); return reinterpret_cast<const char*>(offsets) + offsets[i]; } };
inline u8 GetTextureCount(const Material* m) { return GetUsed(*m).textures; }
// OPEN 0x1160540 _ZN2nn4ui2d8Material15AcquireTexturesEPNS_3gfx6DeviceEPKNS0_11BuildResSetERKNS0_11BuildArgSetEPKNS0_11ResMaterialEPKNS0_13ResTextureMapEPKjPKNS0_18ResVectorParameterE: 22 lines, x27/x28 (texture and name) swapped and the add of 0x10 to the resource comes after the subs
void Material::AcquireTextures(gfx::Device* device, const BuildResSet* resources, const BuildArgSet& args, const ResMaterial* block, const ResTextureMap* maps, const u32* usage, const ResVectorParameter* vectors) {
    const int count = GetTextureCount(this);
    TextureMap* map = static_cast<TextureMap*>(memory); const ResTextureNames* names = static_cast<const ResTextureNames*>(resources->textures); u8 vectorIndex = 0;
    for (u8 i = 0; i < count; ++i, ++map) {
        const char* name = names->GetName(maps[i].index); const TextureInfo* texture = nullptr;
        if ((reinterpret_cast<const u8*>(block)[0x1e] & 0x20) && usage[i] != 0) {
            if (usage[i] & 1) { CaptureTexture* capture = SetCaptureTexture(map, resources, args, name); texture = capture->target; capture->order = 2; }
            else if (usage[i] & 2) {
                if (args.a8) { texture = Layout::NewObj<PlaceholderTextureInfo, 0x10>(name); map->isOwned = 0; map->depth = 0; map->isCaptured = 1; }
                else {
                    VectorTexture* vector; u16 bits;
                    if (args.ownResources != resources) { vector = args.renderTargets->At(args.overrideDepth)->AddVectorTexture(name); const int depth = args.renderTargets->GetTop() - args.overrideDepth; bits = 0x100 | (depth & 7) << 9; }
                    else { vector = args.renderTargets->GetCurrent()->AddVectorTexture(name); bits = 0x100; }
                    *reinterpret_cast<u16*>(map) = (*reinterpret_cast<const u16*>(map) & 0xe0ff) | bits;
                    VectorTextureParameter* parameter = &MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(this)[vectorIndex]; const ResVectorParameter& source = vectors[vectorIndex]; texture = vector->target; parameter->time = source.time; parameter->SetClearColor(source.clearColor[0] / 255.0f, source.clearColor[1] / 255.0f, source.clearColor[2] / 255.0f, source.clearColor[3] / 255.0f); parameter->texture = vector; vector->clearColor = parameter->clearColor; ++vectorIndex;
                }
            }
        } else { texture = resources->accessor->AcquireTexture(device, name); }
        map->texture = texture; map->SetWrap(maps[i].GetWrapS(), maps[i].GetWrapT()); map->SetFilter(maps[i].GetMinFilter(), maps[i].GetMagFilter());
    }
}
// 0x1160e80 _ZN2nn4ui2d8Material17AcquireUserShaderEPNS_3gfx6DeviceERKNS0_11BuildArgSetEPKNS0_11BuildResSetE
bool Material::AcquireUserShader(gfx::Device* device, const BuildArgSet& args, const BuildResSet* resources) {
    typedef bool (*Callback)(ShaderRequest* out, const void* user, const void* p2); ShaderRequest request; const Callback callback = reinterpret_cast<Callback>(const_cast<void*>(args.b0));
    if (callback == nullptr || !callback(&request, args.extUserData, args.b8)) { return false; }
    extra = static_cast<ShaderExtra*>(Layout::AllocateMemory(sizeof(ShaderExtra))); memset(extra, 0, sizeof(ShaderExtra)); extra->vertexSize = request.vertexSize; extra->pixelSize = request.pixelSize; extra->geometrySize = request.geometrySize;
    char name[6]; strcpy(name, request.name); shader = static_cast<const ShaderInfo*>(resources->layout->AcquireFont(device, name)); shaderVariation = 0; bits48 = 0xf; return true;
}
// 0x1161590 _ZN2nn4ui2d8Material16DeleteBlendStateEPNS_3gfx6DeviceE
void Material::DeleteBlendState(gfx::Device* device) {
    if (blendState == nullptr) { return; }
    if (GetBlendKind(this) == 7) { gfx::detail::BlendState* state = static_cast<gfx::detail::BlendState*>(blendState); void* p = state->GetMemory(); static_cast<gfx::detail::BlendState*>(blendState)->Finalize(device); Layout::FreeMemory(p); Layout::DeleteObj(static_cast<gfx::detail::BlendState*>(blendState)); }
    blendState = nullptr;
}
// 0x1161670 _ZN2nn4ui2d8Material10SetUpBlendERNS0_8DrawInfoE
void Material::SetUpBlend(DrawInfo& info) { if (blendState != nullptr) { return; } const int kind = GetBlendKind(this); blendState = const_cast<void*>(GetBlendState(info.graphics, kind)); }
// 0x11620f0 _ZN2nn4ui2d8Material8FinalizeEPNS_3gfx6DeviceE
void Material::Finalize(gfx::Device* device) {
    DeleteBlendState(device); constantsOffset = 0; constants2Offset = 0; if (extra != nullptr) { Layout::FreeMemory(extra); extra = nullptr; }
    DeleteTextures(device); if (memory != nullptr) { Layout::FreeMemory(memory); memory = nullptr; } if (p49 & 0x20) { Layout::FreeMemory(colors); colors = nullptr; }
}
// 0x1165390 _ZN2nn4ui2d8Material5LoadAERNS_3gfx13CommandBufferERNS0_8DrawInfoE
void Material::LoadA(gfx::CommandBuffer& commands, DrawInfo& info) { GpuAddress a; a = info.constants->addresses[info.constants->current]; a.Offset(constantsOffset); const size_t size = GetVertexSize(extra); commands.SetConstantBuffer(shader->GetConstantSlot(shaderVariation), 0, &a, size); }
// 0x1165410 _ZN2nn4ui2d8Material5LoadBERNS_3gfx13CommandBufferERNS0_8DrawInfoE
void Material::LoadB(gfx::CommandBuffer& commands, DrawInfo& info) {
    if (extra == nullptr || extra->geometryOffset == 0) { return; } GpuAddress a; a = info.constants->addresses[info.constants->current]; a.Offset(extra->geometryOffset); commands.SetConstantBuffer(shader->GetGeometrySlot(shaderVariation), 3, &a, extra->geometrySize);
}
// 0x1165490 _ZN2nn4ui2d8Material5LoadCERNS_3gfx13CommandBufferERNS0_8DrawInfoE
void Material::LoadC(gfx::CommandBuffer& commands, DrawInfo& info) {
    if (GetBits().detailed) { GpuAddress a; a = info.constants->addresses[info.constants->current]; a.Offset(constants2Offset); commands.SetConstantBuffer(shader->GetPixelSlot(shaderVariation), 4, &a, 0xe0); }
    else if (GetBits().combiner) { GpuAddress a; a = info.constants->addresses[info.constants->current]; a.Offset(constants2Offset); commands.SetConstantBuffer(shader->GetPixelSlot(shaderVariation), 4, &a, 0x220); }
    else { GpuAddress a; a = info.constants->addresses[info.constants->current]; a.Offset(constants2Offset); const size_t size = extra != nullptr ? 0x90 + static_cast<size_t>(extra->pixelSize) : 0x90; commands.SetConstantBuffer(shader->GetPixelSlot(shaderVariation), 4, &a, size); }
}
const int g_AlphaFunctions[] = { 1, 2, 4, 3, 6, 7, 5, 8 };                 // 0x16ed2c0
// 0x1165590 _ZN2nn4ui2d8Material5LoadDERNS_3gfx13CommandBufferE
void Material::LoadD(gfx::CommandBuffer& commands) {
    if (!GetBits().alphaCompare) { commands.SetBlendState(blendState); return; }
    const ResAlphaCompare* compare = GetAlphaCompare(this); gfx::detail::BlendStateData* state = static_cast<gfx::detail::BlendStateData*>(blendState); pfnc_nvnColorStateSetAlphaTest(&state->colorState, g_AlphaFunctions[compare->function]);
    pfnc_nvnCommandBufferSetAlphaRef(*reinterpret_cast<NVNcommandBuffer**>(reinterpret_cast<u8*>(&commands) + 0xb8), compare->reference); commands.SetBlendState(blendState); state = static_cast<gfx::detail::BlendStateData*>(blendState); pfnc_nvnColorStateSetAlphaTest(&state->colorState, 8);
}
// 0x11651f0 _ZN2nn4ui2d8Material5LoadEERNS_3gfx13CommandBufferERNS0_8DrawInfoE
void Material::LoadE(gfx::CommandBuffer& commands, DrawInfo& info) { LoadD(commands); LoadA(commands, info); LoadB(commands, info); LoadC(commands, info); }
// 0x1165040 _ZN2nn4ui2d8Material8AllocateERNS0_8DrawInfoE
void Material::Allocate(DrawInfo& info) {
    const size_t alignment = info.graphics->constantBufferAlignment;
    constantsOffset = info.constants->Allocate(GetVertexSize(extra), alignment);
    if (GetBits().detailed) { constants2Offset = info.constants->Allocate(0xe0, alignment); } else if (GetBits().combiner) { constants2Offset = info.constants->Allocate(0x220, alignment); }
    else { constants2Offset = info.constants->Allocate(extra != nullptr ? 0x90 + static_cast<size_t>(extra->pixelSize) : 0x90, alignment); }
    if (extra != nullptr && extra->geometrySize != 0) { extra->geometryOffset = info.constants->Allocate(extra->geometrySize, alignment); }
}
} }  // namespace nn::ui2d
