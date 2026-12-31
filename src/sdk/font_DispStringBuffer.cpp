// nn::font::DispStringBuffer: the characters of a text and the vertices that are made of them.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font.h"
namespace nn { namespace font {
namespace {
inline size_t AlignUp(size_t n, size_t alignment) { return (n + alignment - 1) & -alignment; }
inline void Multiply(util::MatrixT4x4fType* out, const util::MatrixT4x3fType& a, const util::MatrixT4x4fType& b) {
    const float32x4_t last = { 0.0f, 0.0f, 0.0f, 1.0f }; util::MatrixT4x4fType r;
    for (int i = 0; i < 4; ++i) {
        float32x4_t v = vmulq_laneq_f32(a.v[0], b.v[i], 0); v = vfmaq_laneq_f32(v, a.v[1], b.v[i], 1); v = vfmaq_laneq_f32(v, a.v[2], b.v[i], 2); r.v[i] = vfmaq_laneq_f32(v, last, b.v[i], 3);
    }
    *out = r;
}
inline size_t GetVertexSize(bool isTransformed) { return isTransformed ? sizeof(TransformVertex) : sizeof(Vertex); }
inline u8 MultiplyColor(u8 a, u8 b) { return static_cast<u8>(static_cast<u32>(a) * b / 255); }
inline float GetCenterY(int center, float y, float height) {
    switch (center) { case 0: return (height + (y + y)) * 0.5f; case 1: return height + y; }
    return 0.0f;
}
inline void WriteVertex(Vertex* p, const CharAttribute& c, float width, float height, float x, float y, const Color4u8& color0, const Color4u8& color1, u32 sheetIndex, float italic) {
    p->width = width; p->height = height; p->x = x; p->y = y; p->area = c.area;
    p->color0 = color0; p->color1 = color1; p->sheetIndex = sheetIndex; p->italic = italic;
}
struct TransformPart { float m00, m01, m02, centerX, m10, m11, m12, centerY, tx, ty, tz; };
inline void MakeTransform(TransformPart* p, const CharTransform& t, float centerX, float centerY, float offsetY, bool isRightToLeft) {
    const float cz = t.cosZ, sz = t.sinZ; const float m11 = cz * t.cosX - sz * (t.sinX * t.sinY), m00 = t.cosY * cz, m01 = cz * (t.sinX * t.sinY) + sz * t.cosX, m02 = sz * t.sinX - cz * (t.cosX * t.sinY), m10 = -(t.cosY * sz), m12 = cz * t.sinX + sz * (t.cosX * t.sinY);
    p->m00 = m00 * t.scaleX; p->m01 = m01 * t.scaleY; p->m02 = m02; p->centerX = centerX; p->m10 = m10 * t.scaleX; p->m11 = m11 * t.scaleY; p->m12 = m12; p->centerY = centerY;
    p->tx = t.x; p->ty = isRightToLeft ? t.y - centerY + offsetY : t.y; p->tz = t.z;
}
inline void WriteTransform(TransformVertex* v, const TransformPart& p) {
    v->m00 = p.m00; v->m01 = p.m01; v->m02 = p.m02; v->centerX = p.centerX; v->m10 = p.m10; v->m11 = p.m11; v->m12 = p.m12; v->centerY = p.centerY; v->tx = p.tx; v->ty = p.ty; v->tz = p.tz;
}
}
// 0x111a630 _ZN2nn4font16DispStringBuffer21GetRequiredMemorySizeEPNS_3gfx6detail6DeviceERKNS1_13InitializeArgE
size_t DispStringBuffer::GetRequiredMemorySize(gfx::detail::Device* device, const InitializeArg& arg) {
    gfx::detail::BufferInfo info; info.SetDefault(); info.access = 0x10;
    const size_t constantSize = AlignUp(sizeof(Matrices), gfx::detail::Buffer::GetBufferAlignment(device, info)) << arg.isDoubleDrawEnabled;
    const size_t vertexSize = AlignUp(GetVertexSize(arg.isTransformEnabled) * arg.charCountMax, gfx::detail::Buffer::GetBufferAlignment(device, info));
    return vertexSize + constantSize + (arg.isShadowEnabled ? vertexSize : 0);
}
// OPEN 0x111a700 _ZN2nn4font16DispStringBuffer19BuildConstantBufferERKNS_4util15MatrixT4x4fTypeEPKNS1_21ConstantBufferContentEbb: 21 words, order of the flag tests
void DispStringBuffer::BuildConstantBuffer(const util::MatrixT4x4fType& projection, const ConstantBufferContent* content, bool isReversed, bool isRightToLeft) {
    static const ConstantBufferContent s_Default;
    if (buffer == nullptr || charCountMax < 1) return;
    const size_t size = AlignUp(sizeof(Matrices), buffer->alignment), total = AlignUp(size << isDoubleDrawEnabled, buffer->alignment);
    if (content == nullptr) content = &s_Default;
    constantOffset = static_cast<u32>(buffer->Allocate(total));
    if (buffer->mapped != nullptr) {
        u8* p = buffer->mapped + constantOffset;
        if (isDoubleDrawEnabled) {
            ConstantBufferContent border = *content;
            border.text.white = content->text.black; border.text.alpha = 255;
            border.shadowText.white = content->shadowText.black;
            WriteConstants(p, projection, border); p = buffer->mapped + (size + constantOffset);
        }
        WriteConstants(p, projection, *content);
    }
    BuildVertices(*content, isReversed, isRightToLeft);
    flags = content->flags; if (content->shadow != nullptr) flags |= 2; if (content->transforms != nullptr) flags |= 4;
}
// OPEN 0x111a930 _ZN2nn4font16DispStringBuffer14WriteConstantsEPvRKNS_4util15MatrixT4x4fTypeERKNS1_21ConstantBufferContentE: 52 words, first draft
void DispStringBuffer::WriteConstants(void* out, const util::MatrixT4x4fType& projection, const ConstantBufferContent& content) {
    if (charCountMax < 1) return;
    util::MatrixT4x4fType matrix;
    if (content.view != nullptr) Multiply(&matrix, *content.view, projection); else matrix = projection;
    if (content.model != nullptr) Multiply(&matrix, *content.model, matrix);
    Matrices* p = static_cast<Matrices*>(out); p->projection = matrix;
    const Interpolation a = content.text, b = content.shadowText;
    p->range[0] = a.white.x - a.black.x; p->range[1] = a.white.y - a.black.y; p->range[2] = a.white.z - a.black.z; p->alpha = a.whiteAlpha * (a.alpha * (1.0f / 255.0f));
    p->black[0] = a.black.x; p->black[1] = a.black.y; p->black[2] = a.black.z; p->black[3] = 0.0f;
    p->shadowRange[0] = b.white.x - b.black.x; p->shadowRange[1] = b.white.y - b.black.y; p->shadowRange[2] = b.white.z - b.black.z; p->shadowAlpha = b.whiteAlpha * (b.alpha * (1.0f / 255.0f));
    p->shadowBlack[0] = b.black.x; p->shadowBlack[1] = b.black.y; p->shadowBlack[2] = b.black.z; p->shadowBlack[3] = 0.0f;
}
// OPEN 0x111aab0 _ZN2nn4font16DispStringBuffer13BuildVerticesERKNS1_21ConstantBufferContentEbb: 3 words, the shadow pointer is read one instruction earlier
void DispStringBuffer::BuildVertices(const ConstantBufferContent& content, bool isReversed, bool isRightToLeft) {
    const size_t size = charCount * GetVertexSize(isTransformEnabled);
    if (content.shadow != nullptr) { const size_t both = size * 2; vertexOffset = static_cast<u32>(buffer->Allocate(AlignUp(both, buffer->alignment))); }
    else vertexOffset = static_cast<u32>(buffer->Allocate(AlignUp(size, buffer->alignment)));
    const float centerOffset = content.centerOffset; const int center = content.center; const ShadowParam* shadow = content.shadow; const CharTransform* transforms = content.transforms;
    u32 used = 0; const u32 n = charCount;
    for (u32 i = 0; i < n; ++i) {
        const u64 texture = chars[i].texture & ~static_cast<u64>(1); u8 k = 0;
        for (; k < used; ++k) if (reinterpret_cast<u64>(textures.uses[k].texture) == texture) break;
        if (k < used) ++textures.uses[k].count;
        else {
            textures.uses[used].texture = reinterpret_cast<const TextureObject*>(texture); textures.uses[used].count = 1; textures.uses[used].flags = 0; textures.uses[used].flags = reinterpret_cast<const u8*>(texture)[0x17]; if (chars[i].texture & 1) textures.uses[used].flags |= 2;
            ++used; if (used > 7) break;
        }
        textureIndices[i] = k;
    }
    textures.count = used; WriteVertices(vertexOffset, transforms, center, centerOffset, shadow, isReversed, isRightToLeft);
}
// 0x111ac40 _ZN2nn4font16DispStringBuffer13WriteVerticesEmPKNS0_13CharTransformEifPKNS0_11ShadowParamEbb
void DispStringBuffer::WriteVertices(size_t offset, const CharTransform* transforms, int center, float centerOffset, const ShadowParam* shadow, bool isReversed, bool isRightToLeft) {
    void* mapped = buffer->mapped; u32 starts[8] = {}; u32 start = 0;
    for (int i = 0; i < textures.count; ++i) { starts[i] = start; start += textures.uses[i].count; }
    u32 counters[8] = {}; if (mapped == nullptr) return;
    const int n = charCount, stride = shadow != nullptr ? 2 : 1;
    if (shadow != nullptr) {
        if (isReversed) { for (int i = n - 1; i >= 0; --i) WriteShadowVertex(offset, transforms, center, centerOffset, *shadow, starts, mapped, stride, counters, i, isRightToLeft); }
        else { for (int i = 0; i < n; ++i) WriteShadowVertex(offset, transforms, center, centerOffset, *shadow, starts, mapped, stride, counters, i, isRightToLeft); }
    }
    if (isReversed) { for (int i = n - 1; i >= 0; --i) WriteTextVertex(offset, transforms, center, centerOffset, starts, mapped, stride, counters, i, isRightToLeft); }
    else { for (int i = 0; i < n; ++i) WriteTextVertex(offset, transforms, center, centerOffset, starts, mapped, stride, counters, i, isRightToLeft); }
}
// OPEN 0x111aeb0 _ZN2nn4font16DispStringBuffer17WriteShadowVertexEmPKNS0_13CharTransformEifRKNS0_11ShadowParamEPKjPviPjib: 103 words, first draft
void DispStringBuffer::WriteShadowVertex(size_t offset, const CharTransform* transforms, int center, float centerOffset, const ShadowParam& shadow, const u32* starts, void* mapped, int stride, u32* counters, int index, bool isRightToLeft) {
    const CharAttribute* const all = chars; const u8 texture = textureIndices[index]; const u32 slot = starts[texture] * stride + counters[texture]++;
    u8* p = static_cast<u8*>(mapped) + (offset + GetVertexSize(transforms != nullptr) * slot);
    const CharAttribute& c = all[index];
    const float width = c.width * shadow.scaleX, height = c.height * shadow.scaleY;
    const float x = (isRightToLeft ? width * -0.5f : c.x) + shadow.x, y = c.height - height + (c.y - shadow.y);
    const float italicWidth = shadow.scaleX * shadow.italic + c.italic, italic = c.height * italicWidth / fontHeight;
    Color4u8 color0 = shadow.color0, color1 = shadow.color1; color0.v[3] = MultiplyColor(color0.v[3], c.alpha); color1.v[3] = MultiplyColor(color1.v[3], c.alpha);
    if (transforms == nullptr) { WriteVertex(static_cast<Vertex*>(static_cast<void*>(p)), c, width, height, x, y, color0, color1, ~static_cast<u32>(c.sheetIndex), italic); static_cast<Vertex*>(static_cast<void*>(p))->italicWidth = italicWidth; return; }
    const float centerX = (width + (x + x) + italicWidth) * 0.5f; float centerY = y;
    if (!isRightToLeft) centerY = GetCenterY(center, y, height) - centerOffset;
    const CharTransform& t = transforms[index]; TransformPart part; MakeTransform(&part, t, centerX, centerY, -shadow.y, isRightToLeft);
    if (isShadowAlphaEnabled) { color0.v[3] = MultiplyColor(color0.v[3], t.color0.v[3]); color1.v[3] = MultiplyColor(color1.v[3], t.color1.v[3]); }
    TransformVertex* v = reinterpret_cast<TransformVertex*>(p);
    WriteVertex(v, c, width, height, x, y, color0, color1, ~static_cast<u32>(c.sheetIndex), italic); WriteTransform(v, part); v->italicWidth = italicWidth;
}
// OPEN 0x111b140 _ZN2nn4font16DispStringBuffer15WriteTextVertexEmPKNS0_13CharTransformEifPKjPviPjib: 29 words, registers of the loop
void DispStringBuffer::WriteTextVertex(size_t offset, const CharTransform* transforms, int center, float centerOffset, const u32* starts, void* mapped, int stride, u32* counters, int index, bool isRightToLeft) {
    const CharAttribute* const all = chars; const u8 texture = textureIndices[index]; const u32 slot = starts[texture] * stride + counters[texture]++;
    u8* p = static_cast<u8*>(mapped) + (offset + GetVertexSize(transforms != nullptr) * slot);
    const CharAttribute& c = all[index];
    const float width = c.width, height = c.height;
    const float x = isRightToLeft ? width * -0.5f : c.x, y = c.y;
    const Color4u8 &base0 = c.color0, &base1 = c.color1; const float italicWidth = c.italic, italic = height * italicWidth / fontHeight;
    if (transforms == nullptr) { WriteVertex(static_cast<Vertex*>(static_cast<void*>(p)), c, width, height, x, y, base0, base1, c.sheetIndex, italic); static_cast<Vertex*>(static_cast<void*>(p))->italicWidth = italicWidth; return; }
    const float centerX = (width + (x + x) + italicWidth) * 0.5f; float centerY = y;
    if (!isRightToLeft) centerY = GetCenterY(center, y, height) - centerOffset;
    const CharTransform& t = transforms[index]; TransformPart part; MakeTransform(&part, t, centerX, centerY, 0.0f, isRightToLeft); Color4u8 color0, color1;
    color0.v[0] = MultiplyColor(base0.v[0], t.color0.v[0]); color0.v[1] = MultiplyColor(base0.v[1], t.color0.v[1]); color0.v[2] = MultiplyColor(base0.v[2], t.color0.v[2]); color0.v[3] = MultiplyColor(base0.v[3], t.color0.v[3]);
    color1.v[0] = MultiplyColor(base1.v[0], t.color1.v[0]); color1.v[1] = MultiplyColor(base1.v[1], t.color1.v[1]); color1.v[2] = MultiplyColor(base1.v[2], t.color1.v[2]); color1.v[3] = MultiplyColor(base1.v[3], t.color1.v[3]);
    TransformVertex* v = reinterpret_cast<TransformVertex*>(p);
    WriteVertex(v, c, width, height, x, y, color0, color1, c.sheetIndex, italic); WriteTransform(v, part); v->italicWidth = italicWidth;
}
} }
