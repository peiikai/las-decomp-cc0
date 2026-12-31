// nn::ui2d: what a pane draws beside itself, a mask and the drop shadow, inner and outer glow. Offsets are certain, all names are guesses.
#pragma once
#include <string.h>
#include "sdk/ui2d_Material.h"
#include "sdk/ui2d_Window.h"
namespace nn { namespace ui2d {
struct TextureMatrix { float m[2][3]; };
void CalculateTextureMatrix(TextureMatrix* out, const TexSrt& srt, const TextureMap& map);            // 0x11627c0
struct ResMask {                                                           // extension 3
    int kind; union { u8 flags; struct { u8 usesPaneCoordinates : 1, hides : 1, bits4 : 6; }; }; u8 padding[3];
    u16 texture; struct { u8 wrap : 2, filter : 2, : 4; } s, t; u32 isCapture : 1, isVector : 1, bitsC : 30;       // 8, 0xa, 0xc
    u16 baseTexture; struct { u8 wrap : 2, filter : 2, : 4; } baseS, baseT; u8 isBaseCapture : 1, bits14 : 7; u8 padding2[3]; TexSrt srt;       // 0x10, 0x14, 0x18
};
struct ShadowColor { float v[4]; };
struct ResShadow {                                                         // extension 4
    int kind; u16 texture; struct { u8 wrap : 2, filter : 2, : 4; } s, t;       // 4, 6
    u8 hasStroke : 1, hasOuterGlow : 1, hasDropShadow : 1, bit3 : 1, hidesPane : 1, hides : 1, bits8 : 2; u8 padding[3]; u8 margin, strokeBlend, outerGlowBlend, dropShadowBlend;       // 8, 0xc
    UNKNOWN(10, 0x20); float strokeSize; ShadowColor strokeColor;          // 0x20
    ShadowColor outerGlowColor; float outerGlowSpread, outerGlowSize;       // 0x34, 0x44
    ShadowColor dropShadowColor; float dropShadowAngle, dropShadowDistance, dropShadowSpread, dropShadowSize;       // 0x4c, 0x5c
};
struct BlurParameters { float angle, distance; ShadowColor color; float spread, size; };
struct PaneBehaviorOwner { PaneBehaviorOwner() : pane(nullptr) {} explicit PaneBehaviorOwner(Pane* p) : pane(p) {} Pane* pane; };
struct PaneBehaviorMask {                                                  // 0x50 bytes
    const ResMask* mask; TextureMap maskTexture, baseTexture; u32 maskConstants; const ShaderInfo* maskShader; int maskVariation;       // 0, 8, 0x10, 0x20, 0x30, 0x38, 0x40
    RenderTarget* target; u32 quadConstants; u8 isMaskDrawn, padding[3];               // 0x48, 0x50, 0x54
};
struct PaneBehaviorShadow {                                                // 0x140 bytes; offsets from the start of PaneBehaviorData - 8
    const ResShadow* shadow; TextureMap shadowTexture; const RenderTarget* shadowSource; RenderTarget *shadowTarget, *resultTargets[3];       // 0x58, 0x60, 0x70, 0x78, 0x80
    u8 isShadowDrawn; u32 shadowQuads[3], blurQuads[3], resultQuads[3], blurConstants[3]; int blurCounts[3]; u32 paneConstants;       // 0x98, 0x9c, 0xa8, 0xb4, 0xc0, 0xcc, 0xd8
    const ShaderInfo* shadowShader; int shadowVariations[22], shadowSlots[22];       // 0xe0, 0xe8, 0x140
};
struct PaneBehaviorData : PaneBehaviorMask, PaneBehaviorShadow {           // from 8 on
    void Reset() { memset(this, 0, 0x190); }
    const ShaderInfo* resultShader; int resultVariation, resultSlot; bool isSharedMask;       // 0x198, 0x1a0, 0x1a4, 0x1a8
};
struct PaneBehavior : PaneBehaviorOwner, PaneBehaviorData {                                                      // 0x1b0 bytes
    PaneBehavior();                                                        // 0x11690f0
    PaneBehavior(const PaneBehavior& other, Pane* pane, gfx::Device* device, Layout* layout, const RenderTargetStack* stack);       // 0x1169bc0
    void Initialize(BuildResult* result, gfx::Device* device, Pane* pane, const BuildArgSet& args);                      // 0x1169140
    void Finalize(gfx::Device* device);                                    // 0x116a280
    void Calculate(DrawInfo& info);                                        // 0x116a3c0
    void Draw(DrawInfo& info, gfx::CommandBuffer& commands);               // 0x116a8f0
    static size_t GetMemorySize(gfx::Device* device, const ResMask* mask, const ResShadow* shadow);       // 0x116b520
    void InitializeMask(BuildResult* result, gfx::Device* device, const ResMask* mask, const BuildArgSet& args);       // 0x11692e0
    void InitializeShadow(gfx::Device* device, const ResShadow* shadow, const BuildArgSet& args);       // 0x1169530
    void InitializeResultShader(gfx::Device* device, Layout* layout, const ResMask* mask, const ResShadow* shadow);       // 0x1169690
    void CreateTargets(gfx::Device* device, Layout* layout, float scale, const ResMask* mask, const ResShadow* shadow);       // 0x1169760
    void CalculateMask(DrawInfo& info); void CalculateMaskQuad(DrawInfo& info, int offset);       // 0x116a5f0, 0x116b670
    void CalculateShadow(DrawInfo& info); int CalculateShadowKind(DrawInfo& info, u32 index);       // 0x116a7b0, 0x116c0f0
    void AllocateConstants(DrawInfo& info, u32 index);                     // 0x116c4a0
    void CalculateBlurQuad(DrawInfo& info, int offset, const BlurParameters& blur, const util::Float2& position, const Size& size, const util::Float2& scale, const util::Float2& texOffset);       // 0x116be50
    int CalculateBlurWeights(DrawInfo& info, int offset, const BlurParameters& blur);       // 0x116ba00
    template <class T> void DrawTexture(DrawInfo& info, gfx::CommandBuffer& commands, T* const& source, const u32& constants);
    void DrawResult(DrawInfo& info, gfx::CommandBuffer& commands, const int* variations, int index, int blend); void DrawShadowKind(DrawInfo& info, gfx::CommandBuffer& commands, u32 index, int blend, bool usesMask);       // -, 0x116c590
    void SetMaskMatrix(MaterialConstants* constants);
    void DrawMaskTarget(DrawInfo& info, gfx::CommandBuffer& commands);     // 0x116ab00
    void DrawShadowTargets(DrawInfo& info, gfx::CommandBuffer& commands); void DrawShadowResult(DrawInfo& info, gfx::CommandBuffer& commands);       // 0x116ac60, 0x116b0e0
    void LoadMask(DrawInfo& info, gfx::CommandBuffer& commands);           // 0x116b890
    bool IsMaskHidden() const { return mask && mask->hides && isMaskDrawn == 0; }
    bool IsShadowHidden() const { return shadow && shadow->hides && isShadowDrawn == 0; }
    bool HidesShadow() const { return shadow != nullptr && shadow->hides && isShadowDrawn != 0; }
    bool ShadowHides() const { return shadow != nullptr && shadow->hides; }
};
size_t AllocatePaneConstants(DrawInfo& info, const Pane* pane);            // 0x1174e40
void LoadShader(DrawInfo& info, gfx::CommandBuffer& commands, const ShaderInfo* shader, int variation);       // 0x1174f60
const u64* GetSampler(GraphicsResource* graphics, int s, int t, int min, int mag);       // 0x1154120
void GetViewMatrix(Matrix34x* matrix, const DrawInfo& info);               // 0x1174b90, a guess
inline void SetOrthographic(Matrix44x* out, float left, float right, float bottom, float top) {
    const float width = 1.0f / (right - left), sx = width + width, tx = -(left + right) * width;
    const float32x4_t row = vcombine_f32(float32x2_t{ sx, 0.0f }, float32x2_t{ 0.0f, tx });
    const float height = 1.0f / (top - bottom), sy = height + height, ty = -(bottom + top) * height;
    out->m[0] = row;
    out->m[1] = vcombine_f32(float32x2_t{ 0.0f, sy }, float32x2_t{ 0.0f, ty });
    out->m[2] = float32x4_t{ 0.0f, 0.0f, -0.002f, -0.0f };
    out->m[3] = float32x4_t{ 0.0f, 0.0f, 0.0f, 1.0f };
}
} }
