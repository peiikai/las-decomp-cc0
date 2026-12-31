// nn::ui2d::Window: a pane with a frame of 1, 2, 4 or 8 textures around its content. Offsets are certain, most member names are guesses.
#pragma once
#include "sdk/ui2d.h"
#include <arm_neon.h>

namespace nn { namespace ui2d {
struct WindowFrameSize { float left, right, top, bottom; };
struct MaterialConstants {                                                 // 0x230 bytes, given to the shaders
    void SetFrameSize(const Size& pane, const WindowFrameSize& frame) {
        paneSize[0] = pane.width; paneSize[1] = pane.height;
        frameSize[0] = frame.left; frameSize[1] = frame.right; frameSize[2] = frame.top; frameSize[3] = frame.bottom;
    }
    Matrix44x projection; float32x4_t view[3];                                   // 0, 0x40
    float textureRows[6][4], colorScale[4]; UNKNOWN(e0, 0x1a0);              // 0x70, 0xd0
    float frameSize[4], paneSize[2];                                       // 0x1a0, 0x1b0
    UNKNOWN(1b8, 0x1c0);
    struct Kept { u64 v[2]; } kept;                                        // 0x1c0, belongs to the material: not copied
    float vertexColors[4][4];                                              // 0x1d0
    float quad[4];                                                         // 0x210
    UNKNOWN(220, 0x22c);
    int vertexFlags;                                                       // 0x22c
};
inline void SetVertexFlags(Material* material, DrawInfo& info, int vertexFlags) { material->GetConstants(info)->vertexFlags = vertexFlags; }
inline void SetBlendFlags(Material* material, const DrawInfo& info) { material->blendFlags = info.blendFlags; }
struct MaterialConstantsData { u64 v[0x46]; };
void DrawQuads(gfx::CommandBuffer& commands, DrawInfo& info);              // 0x1151de0, a guess
void LoadVertices(gfx::CommandBuffer& commands, DrawInfo& info, Material* material);       // 0x1151d70, a guess
const void* GetBlendState(GraphicsResource* graphics, int kind);           // 0x11532c0, a guess
void DrawQuad(DrawInfo& info, MaterialConstants* constants, const util::Float2& position, const Size& size);           // 0x1151b50, a guess
void DrawQuad(DrawInfo& info, MaterialConstants* constants, const util::Float2& position, const Size& size, int texCoordCount, const void* texCoords);     // 0x1151b80, a guess
void* memcpy(void*, const void*, size_t);

class Window : public Pane {                                               // table 0x1c855c8
public:
    Window(BuildResult* result, gfx::Device* device, const struct ResWindow* block, const ResWindow* property, const BuildArgSet& args);      // 0x11761f0
    Window(const Window& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) : Pane(other, device, layout, stack) { CopyFrom(other, device, layout, stack); }
    NN_RUNTIME_TYPEINFO(Pane)                                              // 0x1179ff0
    struct Frame { Frame() : textureFlip(0), material(nullptr) {} u8 textureFlip; Material* material; };
    struct Sizes { s16 inflation[4]; u16 frame[4]; };
    struct Content {
        bool HasVertexColor() const {
            for (int i = 0; i < 4; ++i) for (int k = 0; k < 4; ++k) if (vertexColors[i].v[k] != 0xff) return true;
            return false;
        }
        util::Unorm8x4 vertexColors[4];                                    // 0xe8
        u8 pf8, texCoordCount; const void* texCoords;                      // 0xf8, 0xf9, 0x100
    };
    bool HasVertexColor() const { return content.HasVertexColor() || globalAlpha != 0xff; }
    void SetConstantColors(MaterialConstants* constants) const { for (int i = 0; i < 4; ++i) for (int k = 0; k < 4; ++k) constants->vertexColors[i][k] = content.vertexColors[i].v[k]; }
    void SetConstantFrameSize(MaterialConstants* constants, const WindowFrameSize& frameSize) const { constants->SetFrameSize(size, frameSize); }     // colorRow
    void SetPaneHeight(float value) { size.height = value; dirtyMatrix = true; }

    virtual Material* GetMaterial(int index) const;                        // 0x1176d00
    virtual Material* FindMaterialByName(const char* name, bool recursive);               // 0x1176d80
    virtual const Material* FindMaterialByName(const char* name, bool recursive) const;   // 0x1176e80
    virtual void Calculate(DrawInfo& info, CalculateContext& context, bool force);        // 0x1176e90
    virtual void Finalize(gfx::Device* device);                            // 0x1176b50
    virtual void SetVertexColor(int index, const util::Unorm8x4& color);   // 0x1176c80
    void InitializeSizes(const struct ResWindowSizes* block);              // 0x1176780, a guess
    void CopyFrom(const Window& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack);          // 0x1176850, a guess
    void DrawAround(DrawInfo& info);                                       // 0x1177180, a guess
    void DrawFrame1(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha);              // 0x1177d80
    void DrawShared(DrawInfo& info, gfx::CommandBuffer& commands);         // 0x1177960, a guess
    void DrawEach(DrawInfo& info, gfx::CommandBuffer& commands);           // 0x1177c00, a guess
    void SetIdentityView(MaterialConstants* constants, const Matrix44x& projection) const {
        const float32x4_t r0 = projection.m[0], r1 = projection.m[1], r2 = projection.m[2], r3 = projection.m[3];
        constants->projection.m[0] = r0; constants->projection.m[1] = r1; constants->projection.m[2] = r2; constants->projection.m[3] = r3;
        constants->view[0] = float32x4_t{ 1.0f, 0.0f, 0.0f, 0.0f }; constants->view[1] = float32x4_t{ 0.0f, 1.0f, 0.0f, 0.0f }; constants->view[2] = float32x4_t{ 0.0f, 0.0f, 1.0f, 0.0f };
    }
    void DrawHorizontal(DrawInfo& info);                                   // 0x1177550, a guess
    void DrawHorizontalNoContent(DrawInfo& info);                          // 0x1177890, a guess
    void DrawFrame4(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha);              // 0x11783a0
    void DrawFrame8(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha);              // 0x1178840
    void DrawContent(DrawInfo& info, const util::Float2& base, const WindowFrameSize& frameSize);                                            // 0x1178d10
    void DrawHorizontalFrame1(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha);            // 0x1178e10
    void DrawHorizontalFrame2(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha);            // 0x1179240
    void DrawHorizontalNoContentFrame1(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha);   // 0x1179700
    void DrawHorizontalNoContentFrame2(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha);   // 0x1179b30

    union { struct { s16 inflationLeft, inflationRight, inflationTop, inflationBottom; u16 frameSizeLeft, frameSizeRight, frameSizeTop, frameSizeBottom; }; Sizes sizes; };       // 0xd2 sixteenths, 0xda
    UNKNOWN(e2, 0xe8);
    Content content;                                                       // 0xe8
    u8 kind; s8 frameCount;                                                // 0x108
    union { u8 flags; struct { u8 usesShaderFrame : 1, oneMaterialForAll : 1, hidesContent : 1, hasInflation : 1, bits10a : 4; }; };
    Frame* frames;                                                         // 0x110
    Material* contentMaterial;                                             // 0x118
    u32* constantOffsets; u32 constantOffsetCount;                         // 0x120, 0x128
};
} }
