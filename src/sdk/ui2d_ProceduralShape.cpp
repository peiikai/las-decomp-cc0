// nn::ui2d::Picture: the numbers for a shape that the shader works out: round corners, a line inside, shadows inside and outside, colors over it. All names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d_Picture.h"
extern "C" { float cosf(float x); float sinf(float x); }
namespace nn { namespace ui2d {
struct GpuAddressData { u64 address, p8; };
inline float ToRadian(float degree) { return util::detail::FloatPi / util::detail::FloatDegree180 * degree; }
inline void SetAlpha(float* to, float alpha) { to[3] = alpha; }
inline void SetColor(float* to, const float* from) { for (int i = 0; i < 4; ++i) { to[i] = from[i] / 255.0f; } }
// 0x116e5b0 _ZNK2nn4ui2d7Picture12SetUpCornersEPNS0_24ProceduralShapeConstantsEPKNS0_18ResProceduralShapeE
float Picture::SetUpCorners(ProceduralShapeConstants* constants, const ResProceduralShape* shape) const {
    const float halfWidth = size.width * 0.5f, halfHeight = size.height * 0.5f; float first;
    for (int i = 0; i < 4; ++i) {
        const int index = shape->hasFourCorners ? i : 0; float radius = shape->radii[index]; ClampValue(&radius, 0.0f, halfWidth); ClampValue(&radius, 0.0f, halfHeight);
        constants->scale[0] = 1.0f / halfWidth; constants->scale[1] = 1.0f / halfHeight; ProceduralShapeConstants::Corner& corner = constants->corners[i];
        corner.radius = radius; corner.exponent = shape->exponents[index]; ClampValue(&corner.exponent, 0.5f, 3.0f);
        const float x = radius / halfWidth; corner.x = x == 0.0f ? 0.99999f : 1.0f - x; ClampValue(&corner.x, 0.0f, 1.0f);
        const float y = radius / halfHeight; corner.y = y == 0.0f ? 0.99999f : 1.0f - y; ClampValue(&corner.y, 0.0f, 1.0f);
        if (i == 0) { first = radius; }
    }
    return first;
}
// 0x116e8d0 _ZNK2nn4ui2d7Picture11SetUpShadowEPNS0_24ProceduralShapeConstantsEfbfbiffPKfib
void Picture::SetUpShadow(ProceduralShapeConstants* constants, float radius, bool isUsed, float size, bool knocksOut, int blend, float angle, float distance, const float* color, int type, bool isOuter) const {
    if (!isUsed) { constants->shadowColor[3] = 0.0f; return; }
    ClampValue(&size, 0.0f, 100.0f); constants->shadowSize = size / radius + 0.00001f; constants->shadowBlend = blend;
    ClampValue(&distance, 0.0f, 100.0f); const float radian = ToRadian(angle);
    constants->shadowX = cosf(radian) * (distance / this->size.width) * 2.0f; constants->shadowY = sinf(radian) * (distance / this->size.height) * -2.0f;
    for (int i = 0; i < 4; ++i) { constants->shadowColor[i] = color[i] / 255.0f; constants->shadowType[i] = 0.0f; } constants->shadowType[type] = 1.0f;
    constants->shadowKind = 0.0f; if (isOuter) { constants->shadowKind = knocksOut ? 2.0f : 1.0f; constants->shadowColor[3] *= globalAlpha / 255.0f; }
}
// 0x116ea80 _ZNK2nn4ui2d7Picture14SetUpGradationEPNS0_24ProceduralShapeConstantsEPKNS0_18ResProceduralShapeE
void Picture::SetUpGradation(ProceduralShapeConstants* constants, const ResProceduralShape* shape) const {
    if (!shape->hasGradation) { for (int i = 0; i < 4; ++i) { constants->gradationPoints[i] = -1.0f; } return; }
    constants->gradationBlend = shape->gradationBlend; float last = 0.0f; int end = -1;
    struct Gradation { float points[4], colors[4][4]; }; Gradation* to = reinterpret_cast<Gradation*>(constants->gradationPoints); const Gradation* from = reinterpret_cast<const Gradation*>(shape->gradationPoints);
    for (int i = 0; i < 4; ++i) {
        float point = from->points[i]; ClampValue(&point, 0.0f, 1.0f);
        if (end >= 0) { to->points[i] = 1.0f; { const float* color = shape->gradationColors[end]; SetColor(to->colors[i], color); } } else { to->points[i] = point < last ? last : point; { const float* color = from->colors[i]; SetColor(to->colors[i], color); } last = point; if (point >= 1.0f) { end = i; } }
    }
    const float angle = shape->gradationAngle, turn = angle - static_cast<float>(static_cast<int>(angle / 90.0f)) * 90.0f;
    const float diagonal = 1.0f - __builtin_fabsf(turn / 90.0f - 0.5f) * 2.0f, length = diagonal * 0.41421357f + 1.0f;
    const float aspect = size.width / size.height, inverse = size.height / size.width; const float x = aspect < 1.0f ? 1.0f : aspect, y = inverse < 1.0f ? 1.0f : inverse;
    constants->gradationX = cosf(ToRadian(shape->gradationAngle)) / (length / ((x - 1.0f) * diagonal + 1.0f));
    constants->gradationY = -sinf(ToRadian(shape->gradationAngle)) / (length / ((y - 1.0f) * diagonal + 1.0f));
}
// 0x116ecd0 _ZN2nn4ui2d7Picture16SetUpOuterShadowERNS0_8DrawInfoEPKNS0_18ResProceduralShapeEPKNS0_20ProceduralShapeSlotsE
void Picture::SetUpOuterShadow(DrawInfo& info, const ResProceduralShape* shape, const ProceduralShapeSlots* slots) {
    MaterialConstants* vertex = reinterpret_cast<MaterialConstants*>(info.constants->mapped + slots->shadowVertexOffset); ::memcpy(vertex, GetMaterial()->GetConstants(info), sizeof(MaterialConstants));
    util::Float2 position = GetVtxPos(); float distance = shape->outerShadowDistance; ClampValue(&distance, 0.0f, 100.0f); float x = 0.0f, y = 0.0f;
    if (shape->outerShadowDistance > 0.0f) { const float radian = ToRadian(shape->outerShadowAngle); x = -(cosf(radian) * distance); position.x += x; y = -(sinf(radian) * distance); position.y += y; }
    const float u = x / size.width, v = -y / size.height;
    DrawQuad(info, vertex, position, size, texCoords.size, texCoords.data, u, v);
    for (int i = 0; i < 4; ++i) { vertex->colorScale[i] = 1.0f; }
    ProceduralShapeConstants* constants = reinterpret_cast<ProceduralShapeConstants*>(info.constants->mapped + slots->shadowConstantsOffset);
    const float radius = SetUpCorners(constants, shape); constants->innerStrokeColor.w = 0.0f;
    SetUpShadow(constants, radius, shape->hasOuterShadow, shape->outerShadowSize, shape->knocksOut, shape->outerShadowBlend, shape->outerShadowAngle, shape->outerShadowDistance, shape->outerShadowColor, shape->outerShadowType, true);
    constants->colorOverlayColor.w = 0.0f; constants->gradationPoints[0] = -1.0f;
}
inline void SetUpInnerStroke(ProceduralShapeConstants* constants, const ResProceduralShape* shape, const Matrix34x& globalMatrix) {
    if (shape->hasInnerStroke) { constants->innerStrokeSize = shape->innerStrokeSize; const Matrix34x m = globalMatrix; constants->innerStrokeScale = m.m[2][0] == 0.0f && m.m[1][0] == 0.0f && m.m[0][1] == 0.0f && m.m[2][1] == 0.0f && m.m[0][2] == 0.0f && m.m[1][2] == 0.0f ? 1000000.0f : 1.0f / (0.7f / shape->innerStrokeSize); constants->innerStrokeBlend = shape->innerStrokeBlend; SetColor(&constants->innerStrokeColor.x, shape->innerStrokeColor); } else { constants->innerStrokeColor.w = 0.0f; }
}
inline void SetUpColorOverlay(ProceduralShapeConstants* constants, const ResProceduralShape* shape) {
    if (shape->hasColorOverlay) { constants->colorOverlayBlend = shape->colorOverlayBlend; SetColor(&constants->colorOverlayColor.x, shape->colorOverlayColor); } else { constants->colorOverlayColor.w = 0.0f; }
}
// 0x116e260 _ZN2nn4ui2d7Picture20SetUpProceduralShapeERNS0_8DrawInfoE
void Picture::SetUpProceduralShape(DrawInfo& info) {
    const ResProceduralShape* shape = reinterpret_cast<const ResProceduralShape*>(GetExtensionData(6)); ProceduralShapeSlots* slots = reinterpret_cast<ProceduralShapeSlots*>(FindExtension(0x12)); if (slots == nullptr) { return; }
    if (info.constants->mapped != nullptr) {
        ProceduralShapeConstants* constants = reinterpret_cast<ProceduralShapeConstants*>(info.constants->mapped + slots->constantsOffset); const float radius = SetUpCorners(constants, shape);
        SetUpInnerStroke(constants, shape, globalMatrix);
        SetUpShadow(constants, radius, shape->hasInnerShadow, shape->innerShadowSize, false, shape->innerShadowBlend, shape->innerShadowAngle, shape->innerShadowDistance, shape->innerShadowColor, shape->innerShadowType, false);
        SetUpColorOverlay(constants, shape);
        SetUpGradation(constants, shape);
    }
    if (shape->hasOuterShadow) { SetUpOuterShadow(info, shape, slots); }
}
// 0x116ee80 _ZN2nn4ui2d7Picture15DrawOuterShadowERNS0_8DrawInfoERNS_3gfx13CommandBufferEPKNS0_18ResProceduralShapeEPKNS0_20ProceduralShapeSlotsE
void Picture::DrawOuterShadow(DrawInfo& info, gfx::CommandBuffer& commands, const ResProceduralShape* shape, const ProceduralShapeSlots* slots) {
    int blend; switch (shape->outerShadowBlend) { case 1: blend = 4; break; case 2: blend = 2; break; case 3: blend = 3; break; default: blend = 0; break; }
    commands.SetBlendState(GetBlendState(info.graphics, blend));
    { GpuAddressData a; reinterpret_cast<GpuAddress&>(a) = info.constants->addresses[info.constants->current]; a.address += slots->shadowVertexOffset; commands.SetConstantBuffer(GetMaterial()->shader->GetConstantSlot(GetMaterial()->shaderVariation), 0, &a, sizeof(MaterialConstants)); }
    { GpuAddressData a; reinterpret_cast<GpuAddress&>(a) = info.constants->addresses[info.constants->current]; a.address += slots->shadowConstantsOffset; commands.SetConstantBuffer(slots->slot, 4, &a, sizeof(ProceduralShapeConstants)); }
    DrawQuads(commands, info); GetMaterial()->LoadD(commands); GetMaterial()->LoadA(commands, info);
}
} }  // namespace nn::ui2d
