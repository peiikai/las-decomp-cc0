// level: O3 no-exceptions
// flags: -g
// nn::ui2d::PaneBehavior: masks and shadows of a pane. The names are guesses.
#include <math.h>
#include <string.h>
#include "sdk/base.h"
#include "sdk/ui2d_PaneBehavior.h"
namespace nn { namespace gfx { namespace detail { class Shader { public: int GetInterfaceSlot(int stage, int kind, const char* name) const; }; } } }      // 0x1145cc0
namespace nn { namespace ui2d {
struct VariationTable { static int Find(const VariationTable* table, int kind, size_t keyLength, const void* key); };       // 0x1174120
namespace vg { size_t GetAlignedSize(gfx::Device* device, int access, size_t size); }        // 0x1174910
struct ResNameList { UNKNOWN(0, 0xc); u32 offsets[1]; const char* Get(int i) const { return reinterpret_cast<const char*>(offsets) + offsets[i]; } };
inline GpuAddress GetConstantAddress(const DrawInfo& info, long offset) { GpuAddress address = info.constants->addresses[info.constants->current]; address.Offset(offset); return address; }
const u64* GetSampler(GraphicsResource* graphics, int kind);               // 0x1154140
struct GpuAddressData { u64 address, p8; };
const float g_QuadTexCoords[8] = { 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f };
const int g_ShadowKeys[22] = { 0, 1, 2, 3, 4, 5, 6, 7, 0xe, 0xf, 0x10, 0x11, 0x68, 0x69, 0x6a, 0x6b, 0x72, 0x73, 0x74, 0x75, 8, 0x12 };
// 0x11690f0 _ZN2nn4ui2d12PaneBehaviorC2Ev
PaneBehavior::PaneBehavior() { Reset(); resultShader = nullptr; resultVariation = 0; resultSlot = 0; isSharedMask = 0; }
// OPEN 0x1169140 _ZN2nn4ui2d12PaneBehavior10InitializeEPNS0_11BuildResultEPNS_3gfx6DeviceEPNS0_4PaneERKNS0_11BuildArgSetE: 3 words, the game copies the scale into v0 before the other arguments
void PaneBehavior::Initialize(BuildResult* result, gfx::Device* device, Pane* newPane, const BuildArgSet& args) {
    pane = newPane; Reset(); const ResMask* newMask = reinterpret_cast<const ResMask*>(newPane->GetExtensionData(3)); const ResShadow* newShadow = reinterpret_cast<const ResShadow*>(pane->GetExtensionData(4));
    const ResMask** m = &mask; const ResShadow** sh = &shadow; if (newMask != nullptr) { mask = newMask; InitializeMask(result, device, newMask, args); }
    if (newShadow != nullptr) {
        shadow = newShadow; InitializeShadow(device, newShadow, args); const int index = newShadow->texture; const char* name = static_cast<const ResNameList*>(args.ownResources->textures)->Get(index); const float scale = GetTextureScale(FindCaptureTexture(args.ownResources->captures, name));
        InitializeResultShader(device, args.layout, newMask, newShadow); CreateTargets(device, args.layout, scale, newMask, newShadow);
    } else { InitializeResultShader(device, args.layout, newMask, nullptr); CreateTargets(device, args.layout, 1.0f, newMask, nullptr); }
    *m = nullptr; *sh = nullptr;
}
// 0x1169530 _ZN2nn4ui2d12PaneBehavior16InitializeShadowEPNS_3gfx6DeviceEPKNS0_9ResShadowERKNS0_11BuildArgSetE
void PaneBehavior::InitializeShadow(gfx::Device* device, const ResShadow* newShadow, const BuildArgSet& args) {
    shadow = newShadow; const int index = newShadow->texture; const char* name = static_cast<const ResNameList*>(args.ownResources->textures)->Get(index); CaptureTexture* capture = args.renderTargets->GetCurrent()->AddCaptureTextureWithResource(name);
    capture->order = args.inAlignment ? 1 : 3; shadowTexture.SetTarget(capture->target); shadowTexture.SetWrap(newShadow->s.wrap, newShadow->t.wrap); shadowTexture.SetFilter(newShadow->s.filter, newShadow->t.filter); shadowSource = capture->second;
    const u32 kind = 0x48535244; int key = 0; shadowShader = static_cast<const ShaderInfo*>(args.layout->AcquireShader(device, kind, 1, &key));
    const VariationTable* table = shadowShader->variations; 
    for (int i = 0; i < 22; ++i) { int k = g_ShadowKeys[i]; const int variation = VariationTable::Find(table, kind, 1, &k); shadowVariations[i] = variation; shadowSlots[i] = static_cast<const gfx::detail::Shader*>(shadowShader->GetPixelShader(variation))->GetInterfaceSlot(4, 3, "uDropShadowBlur"); }
}
// 0x1169690 _ZN2nn4ui2d12PaneBehavior22InitializeResultShaderEPNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_7ResMaskEPKNS0_9ResShadowE
void PaneBehavior::InitializeResultShader(gfx::Device* device, Layout* layout, const ResMask* newMask, const ResShadow* newShadow) {
    if (newMask != nullptr) { const u32 kind = 0x4b53414d; int key = 1; resultShader = static_cast<const ShaderInfo*>(layout->AcquireShader(device, kind, 1, &key)); resultVariation = VariationTable::Find(resultShader->variations, kind, 1, &key); }
    else if (newShadow != nullptr) { const u32 kind = 0x48535244; int key = 8; resultShader = static_cast<const ShaderInfo*>(layout->AcquireShader(device, kind, 1, &key)); resultVariation = VariationTable::Find(resultShader->variations, kind, 1, &key); }
    resultSlot = resultShader->GetTextureSlots(resultVariation)[0];
}
// 0x116a7b0 _ZN2nn4ui2d12PaneBehavior15CalculateShadowERNS0_8DrawInfoE
void PaneBehavior::CalculateShadow(DrawInfo& info) {
    paneConstants = AllocatePaneConstants(info, pane); for (int i = 0; i < 3; ++i) { blurCounts[i] = -1; }
    if (shadow->hasStroke && shadow->strokeColor.v[3] > 0.0f) { blurCounts[0] = CalculateShadowKind(info, 0); }
    if (shadow->hasOuterGlow && shadow->outerGlowColor.v[3] > 0.0f) { blurCounts[1] = CalculateShadowKind(info, 1); }
    if (shadow->hasDropShadow && shadow->dropShadowColor.v[3] > 0.0f) { blurCounts[2] = CalculateShadowKind(info, 2); }
    MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + paneConstants);
    if (HidesShadow()) { constants->colorScale[3] = pane->globalAlpha / 255.0f / 255.0f; }
    const util::Float2 position = pane->GetVtxPos(); DrawQuad(info, constants, position, pane->size, 1, g_QuadTexCoords);
}
// 0x116ab00 _ZN2nn4ui2d12PaneBehavior14DrawMaskTargetERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void PaneBehavior::DrawMaskTarget(DrawInfo& info, gfx::CommandBuffer& commands) {
    if (mask == nullptr) { return; }
    if (mask->hides) { if (isMaskDrawn) { return; } } else if (shadow == nullptr) { return; }
    GpuAddressData address; const float clear[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; gfx::ColorTargetView* view = target->GetColorTargetView(); commands.ClearColor(view, clear, nullptr);
    commands.SetRenderTargets(1, &view, nullptr); commands.SetViewportScissorState(target->GetViewportScissorState()); LoadMask(info, commands);
    const ShaderInfo* shader = maskShader; const int variation = maskVariation; const int offset = quadConstants; address = reinterpret_cast<const GpuAddressData&>(info.constants->addresses[info.constants->current]); address.address += offset; const GpuAddress* indices = &info.graphics->quadIndices;
    commands.SetConstantBuffer(shader->constantSlots[variation], 0, &address, sizeof(MaterialConstants)); commands.DrawIndexed(3, 1, indices, 6, 0);
    commands.FlushMemory(0x80); commands.InvalidateMemory(0x20); info.LoadDepthState(commands); if (mask != nullptr && mask->hides) { isMaskDrawn = 1; }
}
// 0x116b890 _ZN2nn4ui2d12PaneBehavior8LoadMaskERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void PaneBehavior::LoadMask(DrawInfo& info, gfx::CommandBuffer& commands) {
    LoadShader(info, commands, maskShader, maskVariation);
    const u64 maskSampler = *GetSampler(info.graphics, maskTexture.wrapS, maskTexture.wrapT, maskTexture.minFilter, maskTexture.magFilter), baseSampler = *GetSampler(info.graphics, baseTexture.wrapS, baseTexture.wrapT, baseTexture.minFilter, baseTexture.magFilter);
    if (!mask->usesPaneCoordinates) {
        commands.SetTextureAndSampler(maskShader->GetTextureSlots(maskVariation)[0], 4, static_cast<const u8*>(baseTexture.texture) + 8, &baseSampler); commands.SetTextureAndSampler(maskShader->GetTextureSlots(maskVariation)[1], 4, static_cast<const u8*>(maskTexture.texture) + 8, &maskSampler);
    } else {
        commands.SetTextureAndSampler(maskShader->GetTextureSlots(maskVariation)[0], 4, static_cast<const u8*>(maskTexture.texture) + 8, &maskSampler); commands.SetTextureAndSampler(maskShader->GetTextureSlots(maskVariation)[1], 4, static_cast<const u8*>(baseTexture.texture) + 8, &baseSampler);
    }
    commands.SetBlendState(GetBlendState(info.graphics, 1));
}
static size_t AddShadowSize(size_t size, gfx::Device* device, bool hides) { size_t count = 2; if (hides) { count = 3; } size += count * vg::GetAlignedSize(device, 0x10, sizeof(MaterialConstants)); return size + vg::GetAlignedSize(device, 0x10, 0xe0); }
// 0x116b520 _ZN2nn4ui2d12PaneBehavior13GetMemorySizeEPNS_3gfx6DeviceEPKNS0_7ResMaskEPKNS0_9ResShadowE
size_t PaneBehavior::GetMemorySize(gfx::Device* device, const ResMask* mask, const ResShadow* shadow) {
    size_t size = 0;
    if (mask != nullptr) { size += vg::GetAlignedSize(device, 0x10, sizeof(MaterialConstants)); if (shadow != nullptr || mask->hides) { size += vg::GetAlignedSize(device, 0x10, sizeof(MaterialConstants)); } }
    if (shadow != nullptr) {
        if (shadow->hasStroke) { size = AddShadowSize(size, device, shadow->hides); }
        if (shadow->hasOuterGlow) { size = AddShadowSize(size, device, shadow->hides); }
        if (shadow->hasDropShadow) { size = AddShadowSize(size, device, shadow->hides); }
        size += vg::GetAlignedSize(device, 0x10, sizeof(MaterialConstants));
    }
    return size;
}
inline void SetTextureRows(float* row0, float* row1, const TextureMatrix& matrix) {
    row0[0] = matrix.m[0][0]; row0[1] = matrix.m[0][1]; row0[2] = 0.0f; row0[3] = matrix.m[0][2]; row1[0] = matrix.m[1][0]; row1[1] = matrix.m[1][1]; row1[2] = 0.0f; row1[3] = matrix.m[1][2];
}
inline void PaneBehavior::SetMaskMatrix(MaterialConstants* constants) {
    TextureMatrix matrix; CalculateTextureMatrix(&matrix, mask->srt, maskTexture); if (mask->usesPaneCoordinates) { SetTextureRows(constants->textureRows[0], constants->textureRows[1], matrix); } else { SetTextureRows(constants->textureRows[2], constants->textureRows[3], matrix); }
}
inline void SetProjection(MaterialConstants* constants, const Matrix44x& projection, const Matrix34x& view) {
    constants->projection = projection; Matrix34x& to = reinterpret_cast<Matrix34x&>(constants->view); const Matrix34x::Row r0 = view.m[0], r1 = view.m[1], r2 = view.m[2]; to.m[0] = r0; to.m[1] = r1; to.m[2] = r2;
}
// 0x116a5f0 _ZN2nn4ui2d12PaneBehavior13CalculateMaskERNS0_8DrawInfoE
void PaneBehavior::CalculateMask(DrawInfo& info) {
    maskConstants = AllocatePaneConstants(info, pane); u8* mapped = info.constants->mapped;
    if (mapped != nullptr) {
        MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(mapped + maskConstants);
        if (mask != nullptr && mask->hides && isMaskDrawn) { const util::Float2 position = pane->GetVtxPos(); constants->colorScale[3] = pane->globalAlpha / 255.0f / 255.0f; DrawQuad(info, constants, position, pane->size, 1, g_QuadTexCoords); }
        else { SetMaskMatrix(constants); const util::Float2 position = pane->GetVtxPos(); DrawQuad(info, constants, position, pane->size, 1, g_QuadTexCoords); }
    }
    if (shadow != nullptr || (mask != nullptr && mask->hides && !isMaskDrawn)) { const u32 offset = AllocatePaneConstants(info, pane); quadConstants = offset; CalculateMaskQuad(info, offset); }
}
// 0x116b670 _ZN2nn4ui2d12PaneBehavior17CalculateMaskQuadERNS0_8DrawInfoEi
void PaneBehavior::CalculateMaskQuad(DrawInfo& info, int offset) {
    Size size; size.width = target->GetSize().width; size.height = target->GetSize().height; util::Float2 position; position.x = size.width * -0.5f; position.y = size.height * 0.5f;
    MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + offset); SetMaskMatrix(constants);
    DrawQuad(info, constants, position, size, 1, g_QuadTexCoords); Matrix44x projection; Matrix34x view; SetOrthographic(&projection, position.x, position.x + size.width, position.y, position.y - size.height); GetViewMatrix(&view, info); SetProjection(constants, projection, view);
}
struct MatrixCopy { u64 v[6]; };
inline void SetPaneMatrix(DrawInfo& info, const Matrix34x& matrix) { reinterpret_cast<MatrixCopy&>(info.matrix) = reinterpret_cast<const MatrixCopy&>(matrix); info.matrixLoaded = 0; }
// 0x116a3c0 _ZN2nn4ui2d12PaneBehavior9CalculateERNS0_8DrawInfoE
void PaneBehavior::Calculate(DrawInfo& info) {
    const MatrixCopy matrix = reinterpret_cast<const MatrixCopy&>(pane->globalMatrix);
    if (mask == nullptr && pane->GetExtensionData(3) != nullptr) { mask = reinterpret_cast<const ResMask*>(pane->GetExtensionData(3)); }
    if (shadow == nullptr && pane->GetExtensionData(4) != nullptr) { shadow = reinterpret_cast<const ResShadow*>(pane->GetExtensionData(4)); }
    if (mask != nullptr) {
        SetPaneMatrix(info, reinterpret_cast<const Matrix34x&>(matrix)); CalculateMask(info);
        RenderTargetTexture* owner = maskTexture.texture != nullptr ? static_cast<const RenderTarget*>(maskTexture.texture)->GetOwner() : nullptr;
        VectorTexture* vector = DynamicCast<VectorTexture>(owner); if (vector != nullptr) { vector->isChanged = 1; }
    }
    if (shadow != nullptr) { SetPaneMatrix(info, reinterpret_cast<const Matrix34x&>(matrix)); CalculateShadow(info); }
}
inline void DrawWithShader(DrawInfo& info, gfx::CommandBuffer& commands, const ShaderInfo* shader, int variation, int offset) {
    GpuAddressData address; address = reinterpret_cast<const GpuAddressData&>(info.constants->addresses[info.constants->current]); address.address += offset;
    const GpuAddress* indices = &info.graphics->quadIndices; const int slot = shader->constantSlots[variation]; commands.SetConstantBuffer(slot, 0, &address, sizeof(MaterialConstants)); commands.DrawIndexed(3, 1, indices, 6, 0);
}
template <class T> inline void PaneBehavior::DrawTexture(DrawInfo& info, gfx::CommandBuffer& commands, T* const& source, const u32& constants) {
    const u64 sampler = *GetSampler(info.graphics, 0, 0, 1, 1); const int offset = constants; const u8* view = reinterpret_cast<const u8*>(source) + 8; LoadShader(info, commands, resultShader, resultVariation); commands.SetTextureAndSampler(resultSlot, 4, view, &sampler);
    pane->Vb0(commands); DrawWithShader(info, commands, resultShader, resultVariation, offset);
}
// 0x116a8f0 _ZN2nn4ui2d12PaneBehavior4DrawERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void PaneBehavior::Draw(DrawInfo& info, gfx::CommandBuffer& commands) {
    DrawMaskTarget(info, commands);
    if (shadow != nullptr) { DrawShadowTargets(info, commands); if (HidesShadow()) { DrawShadowResult(info, commands); } }
    if (mask != nullptr) {
        if (shadow != nullptr && shadow->hidesPane) { return; }
        if (mask->hides && isMaskDrawn) { DrawTexture(info, commands, target, maskConstants); return; }
        LoadMask(info, commands); pane->Vb0(commands); DrawWithShader(info, commands, maskShader, maskVariation, maskConstants);
    } else if (shadow != nullptr && !shadow->hidesPane) { DrawTexture(info, commands, shadowSource, paneConstants); }
}
inline int GetShadowBlend(u8 mode, const int** variation, const int* special) { int blend; switch (mode) { default: blend = 0; break; case 1: blend = 4; *variation = special; break; case 2: blend = 2; break; case 3: blend = 3; break; case 4: blend = 5; break; } return blend; }
inline void PaneBehavior::DrawResult(DrawInfo& info, gfx::CommandBuffer& commands, const int* variations, int index, int blend) {
    const int variation = *variations; const ShaderInfo* shader = shadowShader; LoadShader(info, commands, shader, variation); const u64 sampler = *GetSampler(info.graphics, 0, 0, 1, 1);
    commands.SetTextureAndSampler(shader->GetTextureSlots(static_cast<u8>(variation))[0], 4, reinterpret_cast<const u8*>(resultTargets[index]) + 8, &sampler); commands.SetBlendState(GetBlendState(info.graphics, blend));
    DrawWithShader(info, commands, shader, variation, resultQuads[index]);
}
// 0x116b0e0 _ZN2nn4ui2d12PaneBehavior16DrawShadowResultERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void PaneBehavior::DrawShadowResult(DrawInfo& info, gfx::CommandBuffer& commands) {
    const int *normal = &shadowVariations[20], *special = &shadowVariations[21];
    if (shadow->hasDropShadow) { const int* variation = normal; const int blend = GetShadowBlend(shadow->dropShadowBlend, &variation, special); DrawResult(info, commands, variation, 2, blend); }
    if (shadow->hasOuterGlow) { const int* variation = normal; const int blend = GetShadowBlend(shadow->outerGlowBlend, &variation, special); DrawResult(info, commands, variation, 1, blend); }
    if (shadow->hasStroke) { int blend; const int* variation = normal; switch (shadow->strokeBlend) { default: blend = 0; break; case 1: blend = 4; variation = special; break; case 2: blend = 2; break; case 3: blend = 3; break; case 4: blend = 5; break; } DrawResult(info, commands, variation, 0, blend); }
}
inline void DrawBase(DrawInfo& info, MaterialConstants* constants, const util::Float2& position, const Size& size, const util::Float2& offset) { const float texCoords[8] = { 0.0f - offset.x, 0.0f - offset.y, offset.x + 1.0f, 0.0f - offset.y, 0.0f - offset.x, offset.y + 1.0f, offset.x + 1.0f, offset.y + 1.0f }; DrawQuad(info, constants, position, size, 1, texCoords); Matrix44x projection; Matrix34x matrix; SetOrthographic(&projection, position.x, position.x + size.width, position.y, position.y - size.height); GetViewMatrix(&matrix, info); SetProjection(constants, projection, matrix); }
struct ShadowOffsets { UNKNOWN(0, 0x44); u32 shadowQuads[3], blurQuads[3], resultQuads[3], blurConstants[3]; };       // the same as PaneBehaviorShadow
inline float ToRadian(float degrees) { return degrees * (nn::util::detail::FloatPi / nn::util::detail::FloatDegree180); }
// OPEN 0x116c0f0 _ZN2nn4ui2d12PaneBehavior19CalculateShadowKindERNS0_8DrawInfoEj: about 20 words, the game addresses three arrays from this + 0x58
int PaneBehavior::CalculateShadowKind(DrawInfo& info, u32 index) {
    AllocateConstants(info, index); BlurParameters blur; const ResShadow* resource = shadow;
    switch (index) {
    case 0: blur.color = resource->strokeColor; blur.size = resource->strokeSize; blur.spread = 100.0f; blur.angle = 0.0f; blur.distance = 0.0f; break;
    case 1: blur.color = resource->outerGlowColor; blur.size = resource->outerGlowSize; blur.spread = resource->outerGlowSpread; blur.angle = 0.0f; blur.distance = 0.0f; break;
    case 2: blur.color = resource->dropShadowColor; blur.size = resource->dropShadowSize; blur.spread = resource->dropShadowSpread; blur.angle = resource->dropShadowAngle; blur.distance = resource->dropShadowDistance; break;
    }
    const Size& own = pane->size; const float width = own.width, margin = static_cast<float>(resource->margin) * 2.0f; Size size; size.width = width + margin; size.height = own.height + margin; int count = 0;
    if (!HidesShadow()) {
        const PaneBehavior& view = *this; util::Float2 position; position.x = size.width * -0.5f; position.y = size.height * 0.5f; util::Float2 scale; scale.x = size.width / pane->size.width; scale.y = size.height / pane->size.height;
        util::Float2 offset; offset.x = (scale.x + -1.0f) * 0.5f; offset.y = (scale.y + -1.0f) * 0.5f;
        const int quad = view.shadowQuads[index]; MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + quad); DrawBase(info, constants, position, size, offset);
        CalculateBlurQuad(info, view.blurQuads[index], blur, position, size, scale, offset); count = CalculateBlurWeights(info, view.blurConstants[index], blur);
    }
    if (shadow != nullptr && shadow->hides) {
        const int quad = resultQuads[index]; MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + quad); const util::Float2 base = pane->GetVtxPos();
        const float x = base.x - (size.width - pane->size.width) * 0.5f, y = base.y + (size.height - pane->size.height) * 0.5f; util::Float2 position; position.x = x; position.y = y;
        if (blur.distance > 0.0f) { const float radian = ToRadian(blur.angle); position.x = x - blur.distance * cosf(radian); position.y = y - blur.distance * sinf(radian); }
        constants->colorScale[3] = pane->globalAlpha / 255.0f / 255.0f; DrawQuad(info, constants, position, size, 1, g_QuadTexCoords);
    }
    return count > 0 ? (count - 1) / 4 : 0;
}
// OPEN 0x116be50 _ZN2nn4ui2d12PaneBehavior17CalculateBlurQuadERNS0_8DrawInfoEiRKNS0_14BlurParametersERKNS_4util6Float2ERKNS0_4SizeESA_SA_: the game keeps the zero stores in front of the copy of the first texture coordinates
void PaneBehavior::CalculateBlurQuad(DrawInfo& info, int offset, const BlurParameters& blur, const util::Float2& position, const Size& size, const util::Float2& scale, const util::Float2& texOffset) {
    MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + offset); const util::Float2 base = pane->GetVtxPos();
    const float left = base.x - (size.width - pane->size.width) * 0.5f, up = base.y + (size.height - pane->size.height) * 0.5f; util::Float2 at; at.x = left; at.y = up; float x = 0.0f, y = 0.0f;
    if (blur.distance > 0.0f) { const float radian = ToRadian(blur.angle); x = cosf(radian) * blur.distance; y = sinf(radian) * blur.distance; at.x = left - x; at.y = up - y; }
    x = x / size.width * scale.x; y = y / size.height * scale.y; float texCoords[2][8] = {}; ::memcpy(texCoords[0], g_QuadTexCoords, sizeof(g_QuadTexCoords)); float* t = texCoords[1];
    const float x0 = 0.0f - texOffset.x - x, x1 = texOffset.x + 1.0f - x; t[0] = x0; t[2] = x1; t[4] = x0; t[6] = x1; const float y0 = y + (0.0f - texOffset.y), y1 = y + (texOffset.y + 1.0f); t[1] = y0; t[3] = y0; t[5] = y1; t[7] = y1;
    info.p188 = 0x100;
    if (shadow != nullptr && shadow->hides) { DrawQuad(info, constants, position, size, 2, texCoords); Matrix44x projection; Matrix34x view; SetOrthographic(&projection, position.x, position.x + size.width, position.y, position.y - size.height); GetViewMatrix(&view, info); SetProjection(constants, projection, view); } else { DrawQuad(info, constants, at, size, 2, texCoords); }
}
inline float Max(float a, float b) { return a < b ? b : a; }
struct BlurConstants { float color[4], spread, center, opacity, inverseOpacity, x[16], y[16], weights[16]; };       // 0xe0 bytes
// OPEN 0x116ba00 _ZN2nn4ui2d12PaneBehavior20CalculateBlurWeightsERNS0_8DrawInfoEiRKNS0_14BlurParametersE: 9 words, registers of the weight loop and the sign extension of the offset
int PaneBehavior::CalculateBlurWeights(DrawInfo& info, int offset, const BlurParameters& blur) {
    BlurConstants* constants = reinterpret_cast<BlurConstants*>(info.constants->mapped + offset); memset(constants, 0, sizeof(*constants));
    constants->spread = 1.0f / Max(blur.spread / -100.0f + 1.0f, 1.0f / 255.0f); for (int i = 0; i < 4; ++i) { constants->color[i] = blur.color.v[i] / 255.0f; }
    if (blur.size != 0.0f) {
        float weights[32] = {}; float sum = 0.0f;
        for (int i = 0; i < 32; ++i) { const float x = i / blur.size * 2.8f; const float weight = expf(x * (x * -0.5f)); weights[i] = weight; sum += i == 0 ? weight : weight * 2.0f; }
        for (int i = 0; i < 32; ++i) { weights[i] /= sum; }
        const float width = 1.0f / pane->size.width, height = 1.0f / (pane->size.height + static_cast<float>(shadow->margin * 2)); constants->center = weights[0];
        for (int i = 0; i < 16; ++i) {
            const int k = i * 2 + 1;
            if (k + 1 < 32) { const float weight = weights[k] + weights[k + 1]; float at = 0.0f; if (weight > 0.0f) { at = weights[k + 1] / weight; at += k; } constants->x[i] = width * at; constants->y[i] = height * at; constants->weights[i] = weight; }
            else { constants->x[i] = width * k; constants->y[i] = height * k; constants->weights[i] = weights[k]; }
        }
    } else { for (int i = 1; i < 16; ++i) { constants->weights[i] = 0.0f; } constants->weights[0] = 1.0f; }
    const u8 globalAlpha = pane->globalAlpha; constants->opacity = 1.0f; constants->inverseOpacity = 1.0f;
    if (globalAlpha != 0 && !(shadow != nullptr && shadow->hides)) { const float alpha = globalAlpha; constants->opacity = alpha / 255.0f; constants->inverseOpacity = 255.0f / alpha; }
    int count = 0, i = 0; bool isUsed; do { isUsed = !(constants->weights[i++] < 0.00006103515625f); count += isUsed; } while (isUsed && i < 16); return count;
}
// 0x11692e0 _ZN2nn4ui2d12PaneBehavior14InitializeMaskEPNS0_11BuildResultEPNS_3gfx6DeviceEPKNS0_7ResMaskERKNS0_11BuildArgSetE
void PaneBehavior::InitializeMask(BuildResult* result, gfx::Device* device, const ResMask* newMask, const BuildArgSet& args) {
    const BuildResSet* resources = args.ownResources; const char* names = static_cast<const char*>(resources->textures) + 0xc; mask = newMask;
    if (newMask->isBaseCapture) {
        const int index = newMask->baseTexture; const char* base = static_cast<const ResNameList*>(args.ownResources->textures)->Get(index); CaptureTexture* capture = args.renderTargets->GetCurrent()->AddCaptureTextureWithResource(base);
        capture->order = args.inAlignment ? 1 : 3; baseTexture.SetTarget(capture->target);
    }
    baseTexture.SetWrap(newMask->baseS.wrap, newMask->baseT.wrap); baseTexture.SetFilter(newMask->baseS.filter, newMask->baseT.filter);
    const char* name = names + reinterpret_cast<const u32*>(names)[newMask->texture];
    if (newMask->isCapture) {
        CaptureTexture* capture = args.renderTargets->GetCurrent()->FindCaptureTexture(name);
        if (capture == nullptr) {
            const int index = newMask->texture; const char* own = static_cast<const ResNameList*>(args.ownResources->textures)->Get(index); capture = args.renderTargets->GetCurrent()->AddCaptureTextureWithResource(own); capture->order = args.inAlignment ? 1 : 3; isSharedMask = 1;
        }
        maskTexture.SetTarget(capture->target);
    } else if (newMask->isVector) {
        RenderTargetTextureLifetime* entry = args.renderTargets->GetCurrent(); VectorTexture* vector = entry->AddVectorTexture(name); entry->InitializeVectorTexture(&result->memorySize, device, args.layout, resources->accessor, name);
        maskTexture.SetTarget(vector->target); isSharedMask = 1;
    } else { maskTexture.SetTarget(resources->accessor->AcquireTexture(device, name)); }
    maskTexture.SetWrap(newMask->s.wrap, newMask->t.wrap); maskTexture.SetFilter(newMask->s.filter, newMask->t.filter);
    int key = 0; const u32 kind = 0x4b53414d; maskShader = static_cast<const ShaderInfo*>(args.layout->AcquireShader(device, kind, 1, &key)); maskVariation = VariationTable::Find(maskShader->variations, kind, 1, &key);
}
inline void SetUpTarget(RenderTarget* const& target, gfx::Device* device, Layout* layout, float width, float height, int format) {
    ImageInfo info; const int w = static_cast<int>(width), h = static_cast<int>(height); info.SetWidth(w); info.SetHeight(h); info.SetFormat(format); info.SetAccess(0xa0); info.SetDimension(2); info.SetMipCount(1); CreateRenderTarget(target, device, layout, info, 0);
}
inline void SetUpShadowTarget(RenderTarget* const& target, gfx::Device* device, Layout* layout, float width, float height, int margin, int format) {
    ImageInfo info; const int w = static_cast<int>(width + margin), h = static_cast<int>(height + margin); info.SetWidth(w); info.SetHeight(h); info.SetFormat(format); info.SetAccess(0xa0); info.SetDimension(2); info.SetMipCount(1); CreateRenderTarget(target, device, layout, info, 0);
}
// 0x1169760 _ZN2nn4ui2d12PaneBehavior13CreateTargetsEPNS_3gfx6DeviceEPNS0_6LayoutEfPKNS0_7ResMaskEPKNS0_9ResShadowE
void PaneBehavior::CreateTargets(gfx::Device* device, Layout* layout, float scale, const ResMask* newMask, const ResShadow* newShadow) {
    const Size size = pane->size;
    if (newMask != nullptr && (newShadow != nullptr || newMask->hides)) { target = Layout::NewObj<RenderTarget>(); SetUpTarget(target, device, layout, size.width, size.height, 0xb01); } else { target = nullptr; }
    if (newShadow != nullptr) {
        const float width = size.width * scale, height = size.height * scale; shadowTarget = Layout::NewObj<RenderTarget>(); SetUpShadowTarget(shadowTarget, device, layout, width, height, newShadow->margin * 2, 0x201);
        if (newShadow->hides) {
            if (newShadow->hasStroke) { resultTargets[0] = Layout::NewObj<RenderTarget>(); SetUpShadowTarget(resultTargets[0], device, layout, width, height, newShadow->margin * 2, 0xb01); } else { resultTargets[0] = nullptr; }
            if (newShadow->hasOuterGlow) { resultTargets[1] = Layout::NewObj<RenderTarget>(); SetUpShadowTarget(resultTargets[1], device, layout, width, height, newShadow->margin * 2, 0xb01); } else { resultTargets[1] = nullptr; }
            if (newShadow->hasDropShadow) { resultTargets[2] = Layout::NewObj<RenderTarget>(); SetUpShadowTarget(resultTargets[2], device, layout, width, height, newShadow->margin * 2, 0xb01); } else { resultTargets[2] = nullptr; }
        }
    }
}
// OPEN 0x116c590 _ZN2nn4ui2d12PaneBehavior14DrawShadowKindERNS0_8DrawInfoERNS_3gfx13CommandBufferEjib: the game loads the source texture in two branches, clang joins them to one load
void PaneBehavior::DrawShadowKind(DrawInfo& info, gfx::CommandBuffer& commands, u32 index, int blend, bool usesMask) {
    const int count = blurCounts[index], shadowQuad = shadowQuads[index], blurQuad = blurQuads[index], blurOffset = blurConstants[index]; const TextureInfo* source; if (mask != nullptr) { source = target; } else { source = static_cast<const TextureInfo*>(shadowTexture.texture); } const ShaderInfo* shader = shadowShader;
    const float clear[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; gfx::ColorTargetView* view = shadowTarget->GetColorTargetView(); commands.ClearColor(view, clear, nullptr); commands.SetRenderTargets(1, &view, nullptr); commands.SetViewportScissorState(shadowTarget->GetViewportScissorState());
    int variation = shadowVariations[count]; LoadShader(info, commands, shader, variation); const u64 sampler = *GetSampler(info.graphics, 0x24);
    commands.SetTextureAndSampler(shader->GetTextureSlots(static_cast<u8>(variation))[0], 4, reinterpret_cast<const u8*>(source) + 8, &sampler);
    GpuAddressData address; address = reinterpret_cast<const GpuAddressData&>(info.constants->addresses[info.constants->current]); address.address += blurOffset; { const int slot = shadowSlots[count]; if (slot >= 0) { commands.SetConstantBuffer(slot, 4, &address, 0xe0); } }
    commands.SetBlendState(GetBlendState(info.graphics, 1)); DrawWithShader(info, commands, shader, variation, shadowQuad);
    commands.FlushMemory(0x80); commands.InvalidateMemory(0x20); info.LoadDepthState(commands);
    const int second = count + (blend == 4 ? (usesMask ? 0x10 : 8) : (usesMask ? 0xc : 4)); variation = shadowVariations[second]; LoadShader(info, commands, shader, variation);
    commands.SetTextureAndSampler(shader->GetTextureSlots(static_cast<u8>(variation))[0], 4, reinterpret_cast<const u8*>(shadowTarget) + 8, &sampler);
    if (shadow->bit3) { const ResMask* m = mask; const int slot = shader->GetTextureSlots(static_cast<u8>(variation))[1]; const TextureInfo* from; if (m != nullptr) { from = target; } else { from = static_cast<const TextureInfo*>(shadowTexture.texture); } commands.SetTextureAndSampler(slot, 4, reinterpret_cast<const u8*>(from) + 8, &sampler); }
    { const int slot = shadowSlots[second]; if (slot >= 0) { commands.SetConstantBuffer(slot, 4, &address, 0xe0); } }
    commands.SetBlendState(GetBlendState(info.graphics, blend)); DrawWithShader(info, commands, shader, variation, blurQuad);
}
inline int GetTargetBlend(u8 mode) { int blend; switch (mode) { default: blend = 0; break; case 1: blend = 4; break; case 2: blend = 2; break; case 3: blend = 3; break; case 4: blend = 5; break; } return blend; }
// OPEN 0x116ac60 _ZN2nn4ui2d12PaneBehavior17DrawShadowTargetsERNS0_8DrawInfoERNS_3gfx13CommandBufferE: 10 words, clang drops the check of the shadow in the first of three equal parts
void PaneBehavior::DrawShadowTargets(DrawInfo& info, gfx::CommandBuffer& commands) {
    if (HidesShadow()) { return; }
    gfx::ColorTargetView* view = info.colorTarget; const ScissorInfo scissor = info.scissor; const ViewportInfo viewport = info.viewport;
    if (shadow->hasDropShadow && blurCounts[2] >= 0) {
        ScissorInfo area; ViewportInfo port; int blend;
        if (shadow != nullptr && shadow->hides) {
            gfx::ColorTargetView* to = resultTargets[2]->GetColorTargetView(); int clear[4]; for (int i = 0; i < 4; ++i) { clear[i] = 0xff; } commands.ClearColor(to, reinterpret_cast<const float*>(clear), nullptr);
            const TextureSize size = resultTargets[2]->GetSize(); SetViewport(&port, &area, size.width, size.height); info.colorTarget = to; info.viewport = port; info.scissor = area; blend = 1;
        } else { blend = GetTargetBlend(shadow->dropShadowBlend); }
        DrawShadowKind(info, commands, 2, blend, shadow->bit3);
    }
    if (shadow->hasOuterGlow && blurCounts[1] >= 0) {
        ScissorInfo area; ViewportInfo port; int blend;
        if (shadow != nullptr && shadow->hides) {
            gfx::ColorTargetView* to = resultTargets[1]->GetColorTargetView(); int clear[4]; for (int i = 0; i < 4; ++i) { clear[i] = 0xff; } commands.ClearColor(to, reinterpret_cast<const float*>(clear), nullptr);
            const TextureSize size = resultTargets[1]->GetSize(); SetViewport(&port, &area, size.width, size.height); info.colorTarget = to; info.viewport = port; info.scissor = area; blend = 1;
        } else { blend = GetTargetBlend(shadow->outerGlowBlend); }
        DrawShadowKind(info, commands, 1, blend, shadow->bit3);
    }
    if (shadow->hasStroke && blurCounts[0] >= 0) {
        ScissorInfo area; ViewportInfo port; int blend;
        if (shadow != nullptr && shadow->hides) {
            gfx::ColorTargetView* to = resultTargets[0]->GetColorTargetView(); int clear[4]; for (int i = 0; i < 4; ++i) { clear[i] = 0xff; } commands.ClearColor(to, reinterpret_cast<const float*>(clear), nullptr);
            const TextureSize size = resultTargets[0]->GetSize(); SetViewport(&port, &area, size.width, size.height); info.colorTarget = to; info.viewport = port; info.scissor = area; blend = 1;
        } else { blend = GetTargetBlend(shadow->strokeBlend); }
        DrawShadowKind(info, commands, 0, blend, shadow->bit3);
    }
    if (shadow != nullptr && shadow->hides) { commands.FlushMemory(0x80); commands.InvalidateMemory(0x20); isShadowDrawn = 1; info.colorTarget = view; info.viewport = viewport; info.scissor = scissor; info.LoadDepthState(commands); }
}
// OPEN 0x1169bc0 _ZN2nn4ui2d12PaneBehaviorC2ERKS1_PNS0_4PaneEPNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_17RenderTargetStackE: 9 words, the same place of the scale, and the store of resultSlot
PaneBehavior::PaneBehavior(const PaneBehavior& other, Pane* newPane, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) : PaneBehaviorOwner(newPane) {
    memset(&mask, 0, 0x1a1); const ResMask* newMask = reinterpret_cast<const ResMask*>(pane->GetExtensionData(3)); const ResShadow* newShadow = reinterpret_cast<const ResShadow*>(pane->GetExtensionData(4));
    const ResMask** m = &mask; const ResShadow** sh = &shadow; RenderTargetTextureLifetime* entry = stack->GetCurrent();
    if (newMask != nullptr) {
        static_cast<PaneBehaviorMask&>(*this) = other;
        if (newMask->isBaseCapture) { CaptureTexture* source = DynamicCast<CaptureTexture>(static_cast<const RenderTarget*>(other.baseTexture.texture)->GetOwner()); baseTexture.SetTarget(entry->AddCaptureTexture(nullptr, source)->target); }
        bool* shared = &isSharedMask; if (newMask->isCapture) { CaptureTexture* source = DynamicCast<CaptureTexture>(static_cast<const RenderTarget*>(other.maskTexture.texture)->GetOwner()); maskTexture.SetTarget(entry->AddCaptureTexture(shared, source)->target); }
        else if (newMask->isVector) { VectorTexture* source = DynamicCast<VectorTexture>(static_cast<const RenderTarget*>(other.maskTexture.texture)->GetOwner()); maskTexture.SetTarget(entry->AddVectorTexture(device, layout, source)->target); *shared = true; }
        isMaskDrawn = 0;
    }
    if (newShadow != nullptr) {
        static_cast<PaneBehaviorShadow&>(*this) = other; CaptureTexture* source = DynamicCast<CaptureTexture>(static_cast<const RenderTarget*>(other.shadowTexture.texture)->GetOwner()); CaptureTexture* capture = entry->AddCaptureTexture(nullptr, source); shadowTexture.SetTarget(capture->target); shadowSource = capture->second;
        const float scale = source->scale; isShadowDrawn = 0; InitializeResultShader(device, layout, newMask, newShadow); CreateTargets(device, layout, scale, newMask, newShadow);
    } else { InitializeResultShader(device, layout, newMask, nullptr); CreateTargets(device, layout, 1.0f, newMask, nullptr); }
    *m = nullptr; *sh = nullptr;
}
} }  // namespace nn::ui2d
