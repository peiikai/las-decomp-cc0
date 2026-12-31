// nn::ui2d::DrawInfo: what a layout needs while it is drawn.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
static const float32x4_t Row0 = { 1.0f, 0.0f, 0.0f, 0.0f }, Row1 = { 0.0f, 1.0f, 0.0f, 0.0f }, Row2 = { 0.0f, 0.0f, 1.0f, 0.0f }, Row3 = { 0.0f, 0.0f, 0.0f, 1.0f };
static inline void SetIdentity(Matrix44x* m) { m->m[0] = Row0; m->m[1] = Row1; m->m[2] = Row2; m->m[3] = Row3; }
static inline void SetIdentity(Matrix34x* m) { m->m[0] = Row0; m->m[1] = Row1; m->m[2] = Row2; }
// 0x1151ea0 _ZN2nn4ui2d8DrawInfoC2Ev
DrawInfo::DrawInfo() {
    memset(static_cast<void*>(&graphics), 0, 0xd0); matrixLoaded = 0; stateLoaded = 0; blendFlags = 0; bits18d = 0; recordedShader = nullptr; recordedVariation = 0; locationScale.x = 1.0f; locationScale.y = 1.0f;
    viewport.SetDefault(); scissor.SetDefault(); SetIdentity(&projection); SetIdentity(&view); SetIdentity(&matrix); *reinterpret_cast<u8*>(&matrixLoaded + 3) = 0;
}
// 0x11521f0 _ZN2nn4ui2d8DrawInfo8CopyViewEPv
void DrawInfo::CopyView(void* out) {
    if (matrixLoaded != 0) { return; } matrixLoaded = 1; Matrix34x* to = static_cast<Matrix34x*>(out); const float32x4_t r0 = matrix.m[0], r1 = matrix.m[1], r2 = matrix.m[2]; to->m[0] = r0; to->m[1] = r1; to->m[2] = r2;
}
} }  // namespace nn::ui2d
