// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the shader constants of a pane that is drawn into a texture. All names are guesses.
#include <string.h>
#include "sdk/ui2d_PaneBehavior.h"
namespace nn { namespace ui2d {
struct TextureRows { float m[2][4]; };
// 0x1174e40 _ZN2nn4ui2d21AllocatePaneConstantsERNS0_8DrawInfoEPKNS0_4PaneE
size_t AllocatePaneConstants(DrawInfo& info, const Pane* pane) {
    const size_t alignment = info.graphics->constantBufferAlignment; const size_t offset = info.constants->Allocate(sizeof(MaterialConstants), alignment);
    if (info.constants->mapped != nullptr) {
        MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + offset); memset(constants, 0, sizeof(*constants));
        for (int i = 0; i < 4; ++i) { for (int k = 0; k < 4; ++k) { constants->vertexColors[i][k] = 255.0f; } }
        const Matrix34x::Row r0 = pane->globalMatrix.m[0], r1 = pane->globalMatrix.m[1], r2 = pane->globalMatrix.m[2]; Matrix34x& view = reinterpret_cast<Matrix34x&>(constants->view); view.m[0] = r0; view.m[1] = r1; view.m[2] = r2;
        for (int i = 0; i < 3; ++i) { float (*m)[4] = &constants->textureRows[i * 2]; m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f; m[1][0] = 0.0f; m[1][1] = -1.0f; m[1][2] = 0.0f; m[1][3] = 1.0f; }
        info.ResetLoadState(); for (int i = 0; i < 4; ++i) { constants->colorScale[i] = 1.0f / 255.0f; } info.CopyProjection(constants);
    }
    return offset;
}
// 0x116c4a0 _ZN2nn4ui2d12PaneBehavior17AllocateConstantsERNS0_8DrawInfoEj
void PaneBehavior::AllocateConstants(DrawInfo& info, u32 index) {
    if (!isShadowDrawn) {
        const size_t alignment = info.graphics->constantBufferAlignment;
        shadowQuads[index] = AllocatePaneConstants(info, pane); blurQuads[index] = AllocatePaneConstants(info, pane); blurConstants[index] = info.constants->Allocate(0xe0, alignment);
    }
    if (shadow != nullptr && shadow->hides) { resultQuads[index] = AllocatePaneConstants(info, pane); }
}
} }  // namespace nn::ui2d
