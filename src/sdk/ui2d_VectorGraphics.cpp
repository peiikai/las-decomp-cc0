// The vector graphics behind nn::ui2d::VectorTexture: shapes cut into triangles, drawn with a buffer of points and one of indices.
// There is no name in the game for any of this, all names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
#include "sdk/ui2d_Vector.h"
#include "sdk/ui2d_Window.h"
#include <math.h>
namespace nn { namespace gfx { namespace detail { class Shader { public: int GetInterfaceSlot(int stage, int kind, const char* name) const; }; } }      // 0x1145cc0
namespace util { extern const float FloatPi; } namespace ui2d {
void LoadShader(DrawInfo& info, gfx::CommandBuffer& commands, const ShaderInfo* shader, int variation);      // 0x1174f60
const u64* GetSampler(GraphicsResource* graphics, int kind);               // 0x1154140
int FindVariation(const void* variations, int kind, size_t keyLength, const void* key);     // 0x1174120
namespace vg {
struct CurveKey2 { float position; UNKNOWN(4, 0x14); util::Float2 start, end, startTangent, endTangent; UNKNOWN(34, 0x38); };      // 0x38 bytes
inline float Clamp01(float t) { t = t < 0.0f ? 0.0f : t; return t > 1.0f ? 1.0f : t; }
struct Curve2 {                                                            // a point that moves on Bezier curves
    const CurveKey2* Find(float time) const {
        const CurveKey2* key = nullptr;
        for (long i = 0, last = static_cast<long>(count) - 1; i < last; ++i) { key = &keys[i]; const float end = keys[i + 1].position, start = key->position; if ((start <= time) & (end > time)) { break; } }
        return key;
    }
    util::Float2 Evaluate(float time) const {
        util::Float2 out;
        do {
            if (count < 2) { break; }
            const CurveKey2* key = Find(time);
            if (key != nullptr) {
                const float32x2_t p0 = { key->start.x, key->start.y }, p1 = { key->start.x + key->startTangent.x, key->start.y + key->startTangent.y }, p2 = { key->end.x + key->endTangent.x, key->end.y + key->endTangent.y }, p3 = { key->end.x, key->end.y };
                const float t = Clamp01((time - key->position) / (key[1].position - key->position)), u = 1.0f - t;
                const float a = u * (u * u), b = u * (t * 3.0f * u), c = u * (t * (t * 3.0f)), d = t * (t * t); const float32x2_t r = vadd_f32(vadd_f32(vadd_f32(vmul_n_f32(p0, a), vmul_n_f32(p1, b)), vmul_n_f32(p2, c)), vmul_n_f32(p3, d));
                out.x = r[0]; out.y = r[1];
            } else { out.x = 0.0f; out.y = 0.0f; }
            return out;
        } while (false);
        return value;
    }
    u16 count; union { const CurveKey2* keys; util::Float2 value; };
};
struct Triangles { enum { Kind_Fill, Kind_Stroke }; int kind, start, count; UNKNOWN(c, 0x10); size_t colors; };       // 0x18 bytes, one call to draw
struct Points { int count; size_t offset; size_t indexOffset; };           // where points and indices are in the constant buffer
inline void SetPoints(DrawInfo& info, gfx::CommandBuffer& commands, size_t offset, long count) {
    GpuAddress address; info.constants->buffers[info.constants->current].GetGpuAddress(&address); address.Offset(offset); commands.SetVertexBuffer(0, &address, sizeof(util::Float2), count * sizeof(util::Float2));
}
inline void SetConstants(DrawInfo& info, gfx::CommandBuffer& commands, int slot, int stage, size_t offset, size_t size) {
    if (slot >= 0) { GpuAddress address = info.constants->addresses[info.constants->current]; address.Offset(offset); commands.SetConstantBuffer(slot, stage, &address, size); }
}
inline void SetShapeConstants(DrawInfo& info, gfx::CommandBuffer& commands, const ShaderSlots& slots, size_t constants, size_t colors) { SetConstants(info, commands, slots.constants, 0, constants, 0x40); SetConstants(info, commands, slots.colors, 4, colors, 0x10); }
inline void DrawTriangles(DrawInfo& info, gfx::CommandBuffer& commands, int primitive, size_t offset, int start, int count) {
    const size_t first = offset + start * sizeof(int); GpuAddress address; info.constants->buffers[info.constants->current].GetGpuAddress(&address); address.Offset(first); commands.DrawIndexed(primitive, 2, &address, count, 0);
}
inline void ClearMask(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands) {
    if (shader->callback != nullptr) { shader->callback(info, commands, shader->user); } else { commands.ClearDepthStencil(info.resetTexture, 1.0f, 0, 2, nullptr); info.LoadDepthState(commands); }
}
inline const void* GetDepthState(const DrawInfo& info, size_t offset) { return reinterpret_cast<const u8*>(info.graphics) + offset; }
inline float32x4_t TransformRow(const float32x4_t* b, float32x4_t a) {
    const float32x4_t zero = vdupq_n_f32(0.0f); return vaddq_f32(__builtin_shufflevector(zero, vdupq_laneq_f32(a, 3), 0, 1, 2, 5), vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b[0], a, 0), b[1], a, 1), b[2], a, 2));
}
#define MakeVector(x, y, z, w) vcombine_f32(float32x2_t{ x, y }, float32x2_t{ z, w })
inline void SinCosDegree(float* sin, float* cos, float degrees) {
    const u32 angle = static_cast<u32>(static_cast<s64>(degrees * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatDegree180))); const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24];
    const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; *sin = sample->sin + sample->sinStep * rate; *cos = sample->cos + sample->cosStep * rate;
}
struct Matrix { float32x4_t v[3]; };                                       // three rows
inline void MatrixMultiply(Matrix* out, const Matrix& a, const Matrix& b) {            // first b, then a
    const float32x4_t a0 = a.v[0], a1 = a.v[1], a2 = a.v[2]; const Matrix m = b; const float32x4_t r0 = TransformRow(m.v, a0), r1 = TransformRow(m.v, a1), r2 = TransformRow(m.v, a2);
    out->v[0] = r0; out->v[1] = r1; out->v[2] = r2;
}
inline void MatrixFromTranslation(Matrix* out, float32x4_t p) {
    out->v[0] = __builtin_shufflevector((float32x4_t{ 1.0f, 0.0f, 0.0f, 0.0f }), p, 0, 1, 2, 4); out->v[1] = __builtin_shufflevector((float32x4_t{ 0.0f, 1.0f, 0.0f, 0.0f }), p, 0, 1, 2, 5); out->v[2] = __builtin_shufflevector((float32x4_t{ 0.0f, 0.0f, 1.0f, 0.0f }), p, 0, 1, 2, 6);
}
inline Matrix Multiply(const Matrix& a, const Matrix& b) { Matrix r; const float32x4_t zero = vdupq_n_f32(0.0f); for (int i = 0; i < 3; ++i) { const float32x4_t x = a.v[i]; float32x4_t v = vmulq_laneq_f32(b.v[0], x, 0); v = vfmaq_laneq_f32(v, b.v[1], x, 1); const float32x4_t w = __builtin_shufflevector(zero, vdupq_laneq_f32(x, 3), 0, 1, 2, 5); v = vfmaq_laneq_f32(v, b.v[2], x, 2); r.v[i] = vaddq_f32(w, v); } return r; }
inline void Multiply4(Matrix4* out, const Matrix4& a, const Matrix& b) {
    const float32x4_t zero = vdupq_n_f32(0.0f); Matrix4 r; for (int i = 0; i < 4; ++i) { const float32x4_t x = a.v[i]; float32x4_t v = vmulq_laneq_f32(b.v[0], x, 0); v = vfmaq_laneq_f32(v, b.v[1], x, 1); const float32x4_t w = __builtin_shufflevector(zero, vdupq_laneq_f32(x, 3), 0, 1, 2, 5); v = vfmaq_laneq_f32(v, b.v[2], x, 2); r.v[i] = vaddq_f32(w, v); } *out = r;
}
struct ResTransform { Curve2 position, anchor; Curve scaleX, scaleY, p40, rotation; };     // 0x60 bytes
struct ResLayer { int kind; ResTransform transform; Curve opacity; int id; float start, end; UNKNOWN(84, 0x8c); int parentId; UNKNOWN(90, 0x91); u8 flags; u16 maskIndex; UNKNOWN(94, 0x98); int blockIndex; };              // 8, 0x68, 0x78, 0x7c, 0x80, 0x8c, 0x91, 0x92, 0x98
class MaskTexture { public: virtual ~MaskTexture(); virtual void V10(); virtual void Finalize(gfx::Device* device); const void* GetDescriptorSlot() const { return &slot; } gfx::ColorTargetView* GetColorTarget() { return reinterpret_cast<gfx::ColorTargetView*>(view); } u64 slot; UNKNOWN(10, 0x40); u8 view[8]; };      // 8, 0x40
struct Mask { size_t constants; Path* path; Triangles triangles; };        // 0x28 bytes
struct ResMask { UNKNOWN(0, 4); int kind; ResCurveList list; Curve opacity; UNKNOWN(28, 0x38); };
struct MaskSet {
    void Initialize(gfx::Device* device, Layout* layout, int width, int height, const struct ResShapeMasks& resource);      // 0x1181620
    void Calculate(DrawInfo& info, const Matrix4& view, const Matrix* matrix, float time);
    void Draw(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, int blend);
    void DrawFill(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles, int blend);
    void DrawMask(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles);
    MaskTexture* texture; const ResMask* resources; int count; Mask* masks; ResPath* paths; int pointCount, indexCount; size_t points, indices; PathMemory* memory;             // 0, 8, 0x10, 0x18, 0x20, 0x28, 0x2c, 0x30, 0x38, 0x40
    explicit MaskSet(PathMemory* m) : texture(nullptr), resources(nullptr), count(0), masks(nullptr), paths(nullptr), pointCount(0), indexCount(0), points(0), indices(0), memory(m) {}
};
struct ResArchive;
class Layer;
class LayerBase { public:                                                   // a guess, from the order of the stores in the constructor
    LayerBase(PathMemory* memory, const ResLayer* r, const ResArchive* a) : opacity(1.0f), isVisible(true), matrix(nullptr) {} virtual ~LayerBase(); util::IntrusiveListNode node; float opacity; bool isVisible; Matrix* matrix;
};
class Layer : public LayerBase {
public:
    static void* operator new(size_t size, PathMemory* memory) noexcept { return memory->Allocate(size); }
    static void operator delete(void*) {}
    Layer(PathMemory* memory, const ResLayer* r, const ResArchive* a) : LayerBase(memory, r, a), resource(r), archive(a), parent(nullptr), masks(memory), pathMemory(memory) {}
    void AddChild(Layer* layer) { children.LinkPrev(&layer->node); layer->parent = this; }
    virtual ~Layer(); virtual void Initialize(gfx::Device* device, Layout* layout, int width, int height); virtual void Finalize(gfx::Device* device); virtual void Calculate(DrawInfo& info, const Matrix4& view, float time); virtual void Draw(DrawInfo& info, Shader* shader, gfx::CommandBuffer& commands); virtual size_t GetMemorySize(gfx::Device* device) const; virtual void DrawSelf(DrawInfo& info, Shader* shader, gfx::CommandBuffer& commands);
    void CalculateTransform(Matrix* out, const ResTransform& transform, float time) const;
    static Layer* FromNode(util::IntrusiveListNode* node) { return reinterpret_cast<Layer*>(reinterpret_cast<u8*>(node) - 8); }
    const ResLayer* resource; const ResArchive* archive; const Layer* parent; MaskSet masks; PathMemory* pathMemory; util::IntrusiveListNode children;
};
struct ResFill { u8 kind, isHidden; u16 firstKey; union { u8 flags; u16 allFlags; }; };                 // 2, 4
struct ResKey { u8 kind, flags; UNKNOWN(2, 8); Curve a, b, c; };             // 8, 0x18, 0x28; kind 2 cuts the lines
struct ResGroup { u16 fillCount, matrixIndex; const ResFill* const* fills; u16 keyCount; UNKNOWN(12, 0x18); const ResKey* const* keys; UNKNOWN(20, 0x30); ResTransform transform; UNKNOWN(90, 0xa0); };        // 0, 2, 8, 0x10, 0x18
struct ResPaint { u8 kind, flags; UNKNOWN(2, 8); Curve red, green, blue, alpha; };                // kind 0
struct ResStroke { u8 kind, flags; UNKNOWN(2, 8); int join, cap; Curve width, miterLimit; Curve red, green, blue, alpha; };          // kind 1
struct StrokePoint;
struct Dash { float radius; int segmentCount; const ResStroke* resource; };   // 0x10 bytes
struct Group { size_t constants; size_t* colors; Dash* dashes; Path** paths; u32 triangleCapacity, triangleCount; const Triangles* triangles; };      // 8, 0x10, 0x18, 0x24, 0x28
struct ResMatrix { int parent; UNKNOWN(4, 8); ResTransform transform; Curve opacity; };          // 0x78 bytes
struct ShapeMatrix { Matrix matrix; float opacity; UNKNOWN(34, 0x40); };
size_t GetAlignedSize(gfx::Device* device, int access, size_t size);       // 0x1174910
class Shape : public Layer {                                               // one shape
public:
    Shape(PathMemory* memory, const ResLayer* r, const ResArchive* a);
    void Finalize(gfx::Device* device) override; void Calculate(DrawInfo& info, const Matrix4& view, float time) override;
    void Draw(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands);
    void DrawIfVisible(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands);
    void DrawFill(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles);
    void DrawMask(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles);
    void DrawStroke(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles);
    void CalculateMatrices(float time); void CalculatePaths(float time, DrawInfo& info); void UpdateConstants(float time, DrawInfo& info, const Matrix4& view);        // 0x1184a20, 0x1184cb0, 0x1184e20
    void UpdateGroup(DrawInfo& info, const Matrix4& view, int index, const ResGroup* group, float time);
    Path* CreatePath(const ResPath* resource); void CreateGroups();         // 0x1183210, 0x1182ee0
    void PushIndex(int** indices, int value) { **indices = value; ++*indices; ++strokeIndexCount; }
    void PushPoint(util::Float2** points, float32x2_t p) { (*points)->x = p[0]; (*points)->y = p[1]; ++*points; ++strokePointCount; }
    void WriteMiter(util::Float2** points, int** indices, const Dash& dash, const StrokePoint& point, bool isLast, int first, float time);      // 0x1183e10
    void WriteStroke(util::Float2** points, int** indices, const Dash& dash, const struct StrokePart* parts, int count, bool isClosed, float time);      // 0x1184560
    void WriteRoundEnd(util::Float2** points, int** indices, const Dash& dash, const StrokePoint& point, bool isLast);     // 0x11842e0
    void CountStroke(int contour, const Path* path, int index, const ResFill* fill, int* pointCount, int* indexCount) const {
        const int count = path->GetSegmentCount(contour); const ResGroup* group = &resGroups[index];
        for (size_t i = fill->firstKey; i < group->keyCount; ++i) {
            const Dash dash = groups[index].dashes[i]; const ResStroke* resource = dash.resource; if (resource == nullptr) { continue; } const int segments = dash.segmentCount;
            *pointCount += count * 2 + 2; *indexCount += count * 2 + 2;
            switch (resource->join) {
            case 0: *pointCount += 8; *indexCount += 14; break;
            case 1: *pointCount += segments + 2; *indexCount += (segments + 2) * 2 + 4; break;
            default: break;
            }
        }
    }
    void Count(int* pointCount, int* indexCount, int* strokePointCount, int* strokeIndexCount) const;
    void GetRange(float* start, float* end, const ResGroup* group, const ResFill* fill, float time) const;
    size_t GetConstantSize(gfx::Device* device) const;
    const ResGroup* resGroups = nullptr; Group* groups = nullptr; const ResMatrix* resMatrices = nullptr; ShapeMatrix* matrices = nullptr; u32 groupCount = 0, matrixCount = 0;       // 0xa0, 0xa8, 0xb0, 0xb8, 0xc0, 0xc4
    float tolerance = 0.1f; int pointCount = 0, indexCount = 0; size_t points = 0, indices = 0; // 0xc8, 0xcc, 0xd8, 0xe0
    int strokePointCount = 0, strokeIndexCount = 0; size_t strokePoints = 0, strokeIndices = 0;        // 0xe8, 0xec, 0xf0, 0xf8
};
// 0x11853e0 _ZN2nn4ui2d2vg5Shape8DrawFillERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferEmPKNS1_9TrianglesE
void Shape::DrawFill(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles) {
    const int index = shader->GetIndex(); SetPoints(info, commands, points, pointCount);
    SetShapeConstants(info, commands, shader->slots[index], constants, triangles->colors);
    commands.SetDepthStencilState(GetDepthState(info, 0x37c)); commands.SetBlendState(GetBlendState(info.graphics, 0)); DrawTriangles(info, commands, 3, indices, triangles->start, triangles->count);
    if (info.resetDepthState != nullptr) { commands.SetDepthStencilState(info.resetDepthState); }
}
// 0x11855b0 _ZN2nn4ui2d2vg5Shape8DrawMaskERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferEmPKNS1_9TrianglesE
void Shape::DrawMask(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles) {
    const int index = shader->GetIndex(); SetPoints(info, commands, points, pointCount);
    SetShapeConstants(info, commands, shader->slots[index], constants, triangles->colors);
    commands.SetDepthStencilState(GetDepthState(info, 0x360)); commands.SetBlendState(GetBlendState(info.graphics, 1)); DrawTriangles(info, commands, 3, indices, triangles->start, triangles->count);
    if (info.resetDepthState != nullptr) { commands.SetDepthStencilState(info.resetDepthState); }
}
// 0x1185780 _ZN2nn4ui2d2vg5Shape10DrawStrokeERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferEmPKNS1_9TrianglesE
void Shape::DrawStroke(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles) {
    if (strokePointCount <= 0 || strokeIndexCount <= 0) { return; }
    const int index = shader->GetIndex(); commands.SetDepthStencilState(GetDepthState(info, 0x398)); SetPoints(info, commands, strokePoints, strokePointCount);
    SetShapeConstants(info, commands, shader->slots[index], constants, triangles->colors);
    commands.SetBlendState(GetBlendState(info.graphics, 0)); DrawTriangles(info, commands, 4, strokeIndices, triangles->start, triangles->count);
}
// OPEN 0x1185960 _ZN2nn4ui2d2vg5Shape4DrawERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferE: 2 words, the order of two loads and a constant before a call
void Shape::Draw(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands) {
    const int index = shader->GetIndex(); LoadShader(info, commands, shader->info, shader->slots[index].variation); const u64 sampler = *GetSampler(info.graphics, 0);
    for (int i = 0, count = shader->textureCount; i < count; ++i) { const void* texture = shader->textures[i]; commands.SetTextureAndSampler(shader->slots[index].textures[i], 4, texture, &sampler); }
    for (u32 i = 0; i < groupCount; ++i) {
        if (resGroups[i].fillCount == 0 || resGroups[i].keyCount == 0 || opacity <= 0.0f) { continue; }
        for (u32 k = 0; k < groups[i].triangleCount; ++k) {
            const int last = groups[i].triangleCount - k - 1; const Triangles* triangles = &groups[i].triangles[last];
            ClearMask(info, shader, commands);
            if (triangles->kind == Triangles::Kind_Stroke) { DrawStroke(info, shader, commands, groups[i].constants, triangles); }
            else if (triangles->kind == Triangles::Kind_Fill) {
                for (size_t j = 0; j < groups[i].triangleCount; ++j) { const Triangles* other = &groups[i].triangles[j]; if (triangles->kind == Triangles::Kind_Fill && other->colors == triangles->colors) { DrawMask(info, shader, commands, groups[i].constants, other); } }
                DrawFill(info, shader, commands, groups[i].constants, triangles);
            }
        }
    }
}
// 0x1185c10 _ZN2nn4ui2d2vg5Shape13DrawIfVisibleERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferE
void Shape::DrawIfVisible(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands) { if (isVisible && (pointCount > 0 || strokePointCount > 0)) { Draw(info, shader, commands); } }
// 0x1181de0 _ZN2nn4ui2d2vg7MaskSet8DrawFillERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferEmPKNS1_9TrianglesEi
void MaskSet::DrawFill(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles, int blend) {
    SetPoints(info, commands, points, pointCount);
    SetShapeConstants(info, commands, shader->slots[0], constants, triangles->colors);
    commands.SetDepthStencilState(GetDepthState(info, 0x37c)); commands.SetBlendState(GetBlendState(info.graphics, blend)); DrawTriangles(info, commands, 3, indices, triangles->start, triangles->count);
    if (info.resetDepthState != nullptr) { commands.SetDepthStencilState(info.resetDepthState); }
}
// 0x1181fa0 _ZN2nn4ui2d2vg7MaskSet8DrawMaskERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferEmPKNS1_9TrianglesE
void MaskSet::DrawMask(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, size_t constants, const Triangles* triangles) {
    SetPoints(info, commands, points, pointCount);
    SetShapeConstants(info, commands, shader->slots[0], constants, triangles->colors);
    commands.SetDepthStencilState(GetDepthState(info, 0x360)); commands.SetBlendState(GetBlendState(info.graphics, 1)); DrawTriangles(info, commands, 3, indices, triangles->start, triangles->count);
    if (info.resetDepthState != nullptr) { commands.SetDepthStencilState(info.resetDepthState); }
}
// 0x1182150 _ZN2nn4ui2d2vg7MaskSet4DrawERNS0_8DrawInfoEPKNS1_6ShaderERNS_3gfx13CommandBufferEi
void MaskSet::Draw(DrawInfo& info, const Shader* shader, gfx::CommandBuffer& commands, int blend) {
    LoadShader(info, commands, shader->info, shader->slots[0].variation);
    for (int i = 0; i < count; ++i) { const Triangles* triangles = &masks[i].triangles; ClearMask(info, shader, commands); DrawMask(info, shader, commands, masks[i].constants, triangles); DrawFill(info, shader, commands, masks[i].constants, triangles, blend); }
}
// 0x11823a0 _ZN2nn4ui2d2vg5Layer8FinalizeEPNS_3gfx6DeviceE
void Layer::Finalize(gfx::Device* device) {
    if (masks.count > 0) { for (int i = 0; i < masks.count; ++i) { masks.masks[i].path->Finalize(); masks.masks[i].path->~Path(); } masks.masks = nullptr; masks.paths = nullptr; }
    if (masks.texture != nullptr) { masks.texture->Finalize(device); masks.texture = nullptr; }
    matrix = nullptr;
    for (util::IntrusiveListNode* n = children.next; &children != n;) { Layer* child = FromNode(n); util::IntrusiveListNode* next = n->next; child->Finalize(device); child->~Layer(); n = next; }
}
// OPEN 0x1182640 _ZNK2nn4ui2d2vg5Layer18CalculateTransformEPNS1_6MatrixERKNS1_12ResTransformEf: size exact; the zeros of the two curves are made for y and copied to x in the game, here the other way round, and registers follow
void Layer::CalculateTransform(Matrix* out, const ResTransform& transform, float time) const {
    const util::Float2 anchor = transform.anchor.Evaluate(time);
    Matrix a; MatrixFromTranslation(&a, float32x4_t{ -anchor.x, -anchor.y, 0.0f, 0.0f });
    const float scaleX = transform.scaleX.Evaluate(time), scaleY = transform.scaleY.Evaluate(time), rotation = transform.rotation.Evaluate(time); const util::Float2 position = transform.position.Evaluate(time);
    float sin, cos; SinCosDegree(&sin, &cos, rotation);
    Matrix m; m.v[0] = MakeVector(scaleX * cos, -(scaleY * sin), 0.0f, position.x); m.v[1] = MakeVector(scaleX * sin, scaleY * cos, 0.0f, position.y); m.v[2] = MakeVector(0.0f, 0.0f, 1.0f, 0.0f);
    MatrixMultiply(out, m, a);
}
// 0x1182490 _ZN2nn4ui2d2vg5Layer9CalculateERNS0_8DrawInfoERKNS1_7Matrix4Ef
void Layer::Calculate(DrawInfo& info, const Matrix4& view, float time) {
    if (resource != nullptr) {
        if (resource->start > time || resource->end <= time) { isVisible = false; return; }
        isVisible = true; Matrix local; CalculateTransform(&local, resource->transform, time); const float o = resource->opacity.Evaluate(time);
        if (parent != nullptr) { MatrixMultiply(matrix, *parent->matrix, local); } else { *matrix = local; }
        opacity = o;
    }
    if (masks.count > 0) { masks.Calculate(info, view, matrix, time); }
    for (util::IntrusiveListNode* n = children.next; n != &children; n = n->next) { FromNode(n)->Calculate(info, view, time); }
}
// 0x11829c0 _ZN2nn4ui2d2vg5Layer4DrawERNS0_8DrawInfoEPNS1_6ShaderERNS_3gfx13CommandBufferE
void Layer::Draw(DrawInfo& info, Shader* shader, gfx::CommandBuffer& commands) {
    if (masks.count > 0) {
        gfx::ColorTargetView* target = info.colorTarget; gfx::ColorTargetView* own = masks.texture->GetColorTarget();
        commands.ClearColor(own, 0.0f, 0.0f, 0.0f, 0.0f, nullptr); info.colorTarget = own; info.LoadDepthState(commands); masks.Draw(info, shader, commands, 2); commands.FlushMemory(0x80); commands.InvalidateMemory(0x20);
        info.colorTarget = target; info.LoadDepthState(commands); shader->textures[shader->textureCount] = masks.texture->GetDescriptorSlot(); ++shader->textureCount;
    }
    DrawSelf(info, shader, commands);
    for (util::IntrusiveListNode* n = children.next; n != &children; n = n->next) { FromNode(n)->Draw(info, shader, commands); }
    if (masks.count < 1) { return; }
    const int count = shader->textureCount - 1; if (count >= 0) { shader->textureCount = count; }
}
// 0x1183680 _ZNK2nn4ui2d2vg5Shape15GetConstantSizeEPNS_3gfx6DeviceE
size_t Shape::GetConstantSize(gfx::Device* device) const {
    int i = 0; size_t size = 0;
    for (; i < masks.count; ++i) { size += GetAlignedSize(device, 0x10, 0x40); size += GetAlignedSize(device, 0x10, 0x10); }
    for (u32 i = 0; i < groupCount; ++i) {
        const ResGroup* group = &resGroups[i]; size += GetAlignedSize(device, 0x10, 0x40);
        for (int k = 0; k < group->keyCount; ++k) { if (resGroups[i].keys[k]->kind <= 1) { size += GetAlignedSize(device, 0x10, 0x10); } }
    }
    return size;
}
// 0x11834b0 _ZN2nn4ui2d2vg5Shape8FinalizeEPNS_3gfx6DeviceE
void Shape::Finalize(gfx::Device* device) {
    if (groups != nullptr) {
        for (u32 i = 0; i < groupCount; ++i) {
            const ResGroup* group = &resGroups[i]; Group* g = &groups[i];
            if (g->dashes != nullptr) { g->dashes = nullptr; } if (g->colors != nullptr) { g->colors = nullptr; } if (g->triangles != nullptr) { g->triangles = nullptr; }
            for (int k = 0; k < group->fillCount; ++k) { if (g->paths[k] != nullptr) { g->paths[k]->Finalize(); g->paths[k]->~Path(); } }
        }
        groups = nullptr;
    }
    Layer::Finalize(device);
}
// OPEN 0x1184a20 _ZN2nn4ui2d2vg5Shape17CalculateMatricesEf: the two running offsets have each other's register, and one zero vector
void Shape::CalculateMatrices(float time) {
    for (u32 i = 0; i < matrixCount; ++i) {
        const ResMatrix* resource = &resMatrices[i]; float o = resource->opacity.Evaluate(time); const int parent = resMatrices[i].parent;
        if (parent >= 0) { const ShapeMatrix* p = &matrices[parent]; Matrix local; CalculateTransform(&local, resMatrices[i].transform, time); matrices[i].matrix = Multiply(p->matrix, local); o *= p->opacity; }
        else { CalculateTransform(&matrices[i].matrix, resMatrices[i].transform, time); }
        matrices[i].opacity = o;
    }
}
// 0x1184b70 _ZNK2nn4ui2d2vg5Shape8GetRangeEPfS3_PKNS1_8ResGroupEPKNS1_7ResFillEf
void Shape::GetRange(float* start, float* end, const ResGroup* group, const ResFill* fill, float time) const {
    float s = 0.0f, e = 1.0f;
    for (size_t i = fill->firstKey; i < group->keyCount; ++i) {
        const ResKey* key = group->keys[i];
        if ((key->flags & 1) || key->kind != 2 || !(fill->flags & 4)) { continue; }
        const float range = e - s, a = s + range * key->a.Evaluate(time), b = s + range * key->b.Evaluate(time);
        e = a > b ? a : b; s = a > b ? b : a;
        if (e - s < 1.0f) {
            float offset = key->c.Evaluate(time);
            if (offset > 1.0f) { offset -= static_cast<int>(offset); }
            if (offset < 0.0f) { offset += 1.0f; }
            s += offset; e += offset; s = s > 1.0f ? 1.0f : s; e = e > 1.0f ? 1.0f : e;
        }
    }
    *start = s; *end = e;
}
// 0x1184cb0 _ZN2nn4ui2d2vg5Shape14CalculatePathsEfRNS0_8DrawInfoE
void Shape::CalculatePaths(float time, DrawInfo& info) {
    for (u32 i = 0; i < groupCount; ++i) {
        const ResGroup* group = &resGroups[i]; Group* g = &groups[i];
        for (int k = 0; k < group->fillCount; ++k) { if (g->paths[k] != nullptr) { g->paths[k]->Calculate(time, info); } }
        for (int k = 0; k < group->keyCount; ++k) {
            Dash* dash = &g->dashes[k]; if (dash->resource == nullptr) { continue; }
            const float radius = dash->resource->width.Evaluate(time) * 0.5f; dash->radius = radius;
            const float angle = acosf(-2.0f / radius + 1.0f); dash->segmentCount = angle > 0.0f ? static_cast<int>(util::FloatPi / angle) + 1 : 1;
        }
    }
}
// 0x1185350 _ZN2nn4ui2d2vg5Shape9CalculateERNS0_8DrawInfoERKNS1_7Matrix4Ef
void Shape::Calculate(DrawInfo& info, const Matrix4& view, float time) {
    Layer::Calculate(info, view, time);
    if (isVisible) { CalculateMatrices(time); CalculatePaths(time, info); UpdateConstants(time, info, view); }
}
inline size_t AllocateConstants(DrawInfo& info, size_t size) { const size_t alignment = info.graphics->constantBufferAlignment; const size_t aligned = (size + alignment - 1) & ~(alignment - 1); ConstantBuffer* c = info.constants; if (c->isAtomic) { return __atomic_fetch_add(c->sharedOffset, aligned, __ATOMIC_ACQ_REL); } const size_t old = c->offset; c->offset += aligned; return old; }
inline size_t MakeColor(DrawInfo& info, float r, float g, float b, float a) {
    const size_t offset = AllocateConstants(info, 0x10); float* out = reinterpret_cast<float*>(info.constants->mapped + offset); out[0] = r; out[1] = g; out[2] = b; out[3] = a; return offset;
}
// OPEN 0x11837a0 _ZN2nn4ui2d2vg5Shape11UpdateGroupERNS0_8DrawInfoERKNS1_7Matrix4EiPKNS1_8ResGroupEf: 17 lines, the order of the copy of the matrix and the place where index is widened
void Shape::UpdateGroup(DrawInfo& info, const Matrix4& view, int index, const ResGroup* group, float time) {
    float alpha = opacity; Matrix local;
    if (matrixCount > 0) { const ShapeMatrix& m = matrices[resGroups[index].matrixIndex]; local = m.matrix; alpha *= m.opacity; } else { CalculateTransform(&local, group->transform, time); }
    Matrix world; MatrixMultiply(&world, *matrix, local); Matrix4 all; Multiply4(&all, view, world);
    const size_t offset = AllocateConstants(info, 0x40); *reinterpret_cast<Matrix4*>(info.constants->mapped + offset) = all; groups[index].constants = offset;
    for (int i = 0; i < group->keyCount; ++i) {
        const ResKey* key = group->keys[i];
        if (key->kind <= 1) { switch (key->kind) { case 0: { const ResPaint* c = reinterpret_cast<const ResPaint*>(key); const float r = c->red.Evaluate(time), g = c->green.Evaluate(time), b = c->blue.Evaluate(time), a = c->alpha.Evaluate(time) * alpha; groups[index].colors[i] = MakeColor(info, r, g, b, a); } break; case 1: { const ResStroke* c = reinterpret_cast<const ResStroke*>(key); const float r = c->red.Evaluate(time), g = c->green.Evaluate(time), b = c->blue.Evaluate(time), a = c->alpha.Evaluate(time) * alpha; groups[index].colors[i] = MakeColor(info, r, g, b, a); } break; default: break; } } else { groups[index].colors[i] = 0; }
    }
}
// OPEN 0x1183b30 _ZNK2nn4ui2d2vg5Shape5CountEPiS3_S3_S3_: 13 lines, k * 8 is worked out once for both arrays in the game, and one compare has its sides swapped
void Shape::Count(int* pointCount, int* indexCount, int* strokePointCount, int* strokeIndexCount) const {
    for (u32 i = 0; i < groupCount; ++i) {
        const ResGroup* group = &resGroups[i];
        if (group->fillCount == 0 || group->keyCount == 0 || opacity <= 0.0f) { continue; }
        for (size_t k = 0; k < group->fillCount; ++k) {
            const ResFill* fill = group->fills[k]; if (fill->allFlags == 0 || (fill->isHidden & 1)) { continue; }
            const Path* path = groups[i].paths[k]; const u32 count = path->GetContourCount();
            for (u32 c = 0; c < count; ++c) { CountStroke(c, path, i, fill, strokePointCount, strokeIndexCount); }
            const int n = path->GetPointCount(); *pointCount += n;
            for (size_t m = fill->firstKey; m < group->keyCount; ++m) {
                const ResKey* key = group->keys[m];
                if (key->kind == 0) { *indexCount += n * 3; } else if (key->kind == 1 && count > 1 && reinterpret_cast<const ResStroke*>(key)->join != 0) { *strokeIndexCount += 2; }
            }
        }
    }
}
// 0x1183210 _ZN2nn4ui2d2vg5Shape10CreatePathEPKNS1_7ResPathE
Path* Shape::CreatePath(const ResPath* resource) {
    Path* path = nullptr;
    switch (resource->kind) {
    case 0: { PathMemory* memory = pathMemory; CurvePath* p = new (memory) CurvePath(memory, resource); p->tolerance = tolerance; path = p; break; }
    case 1: { PathMemory* memory = pathMemory; path = new (memory) EllipsePath(memory, resource); break; }
    case 2: { PathMemory* memory = pathMemory; path = new (memory) RectanglePath(memory, resource); break; }
    case 3: { PathMemory* memory = pathMemory; StarPath* p = new (memory) StarPath(memory, resource); p->tolerance = tolerance; path = p; break; }
    default: break;
    }
    if (path != nullptr) { path->Initialize(); }
    return path;
}
inline u8* AlignAddress(u8* p, size_t alignment) { return reinterpret_cast<u8*>((reinterpret_cast<size_t>(p) + (alignment - 1)) & -alignment); }
inline void SetPart(BufferPart* part, u8* address, const u8* base) { part->address = address; part->offset = address - base; }
inline void ReservePoints(PathPoints* out, DrawInfo& info, int pointCount, int indexCount, int strokePointCount, int strokeIndexCount, size_t scratchSize) {      // from the end of the buffer
    const size_t pointAlignment = info.graphics->vertexBufferAlignment, indexAlignment = info.graphics->indexBufferAlignment;
    const size_t p = pointCount * sizeof(util::Float2), n = indexCount * sizeof(int), sp = strokePointCount * sizeof(util::Float2), sn = strokeIndexCount * sizeof(int);
    const size_t offset = info.constants->AllocateFromEnd(p + sp + 4 + scratchSize + n + sn + (pointAlignment + indexAlignment) * 2); u8* const base = info.constants->mapped; u8* a = base + offset;
    a = AlignAddress(a, 4); a = AlignAddress(a, pointAlignment); SetPart(&out->points, a, base); a = AlignAddress(a + p, indexAlignment); SetPart(&out->indices, a, base);
    a = AlignAddress(a + n, pointAlignment); SetPart(&out->strokePoints, a, base); a = AlignAddress(a + sp, indexAlignment); SetPart(&out->strokeIndices, a, base);
    if (scratchSize > 0) { out->scratch = a + sn; }
}
// OPEN 0x11819e0 _ZN2nn4ui2d2vg7MaskSet9CalculateERNS0_8DrawInfoERKNS1_7Matrix4EPKNS1_6MatrixEf: size exact, 50 lines, registers in the reservation of the points and the order inside the matrix product
void MaskSet::Calculate(DrawInfo& info, const Matrix4& view, const Matrix* matrix, float time) {
    for (int i = 0; i < count; ++i) { masks[i].path->Calculate(time, info); }
    int points_ = 0, indices_ = 0;
    for (int i = 0; i < count; ++i) { const Path* path = masks[i].path; for (int c = 0, n = path->GetContourCount(); c != n; ++c) { points_ += path->GetPointCount(); indices_ += path->GetPointCount() * 3; } }
    if (points_ == 0) { return; }
    PathPoints parts; ReservePoints(&parts, info, points_, indices_, 0, 0, 0);
    pointCount = 0; indexCount = 0; points = parts.points.offset; indices = parts.indices.offset;
    for (int i = 0; i < count; ++i) {
        const ResMask* resource = &resources[i];
        Matrix4 all; Multiply4(&all, view, *matrix);
        const size_t offset = AllocateConstants(info, 0x40); *reinterpret_cast<Matrix4*>(info.constants->mapped + offset) = all; masks[i].constants = offset;
        masks[i].triangles.colors = MakeColor(info, 1.0f, 1.0f, 1.0f, resource->opacity.Evaluate(time));
        const int start = indexCount; masks[i].path->Write(&parts.points, &pointCount, &parts.indices, &indexCount, nullptr);
        masks[i].triangles.start = start; masks[i].triangles.count = indexCount - start;
    }
}
inline u32 CountPaints(const ResGroup* group) { u32 count = 0; for (int k = 0; k < group->fillCount; ++k) { const ResFill* fill = group->fills[k]; const int n = group->keyCount; const ResKey* const* keys = group->keys; for (int m = fill->firstKey; m < n; ++m) { if (keys[m]->kind < 2) { ++count; } } } return count; }
struct ResShapeMask { UNKNOWN(0, 4); int kind; u32 curveCount; UNKNOWN(c, 0x38); }; struct ResShapeMasks { u16 count; const ResShapeMask* masks; };
struct ResArchive { UNKNOWN(0, 0xa0); const ResShapeMasks* masks; };
struct ResShape { UNKNOWN(0, 0x91); u8 flags; u16 maskIndex; UNKNOWN(94, 0xa0); const ResMatrix* matrices; u32 groupCount; u16 matrixCount; const ResGroup* groups; static size_t GetMemorySize(const ResShape* shape, const ResArchive* archive); };        // 0x91, 0x92, 0xa8, 0xac, 0xb0
inline int CountMasks(const ResShapeMasks& r) { int count = 0; for (int i = 0; i < r.count; ++i) { if (r.masks[i].kind != 0) { ++count; } } return count; }
inline size_t GetMaskMemorySize(const ResShapeMasks& r) {
    const int count = CountMasks(r); if (count == 0) { return 0; }
    size_t size = 0xd8 + count * size_t(0x88); for (int i = 0; i < r.count; ++i) { if (r.masks[i].kind != 0) { size += r.masks[i].curveCount * size_t(0x18); } }
    return size;
}
// 0x1182b20 _ZN2nn4ui2d2vg8ResShape13GetMemorySizeEPKS2_PKNS1_10ResArchiveE
size_t ResShape::GetMemorySize(const ResShape* shape, const ResArchive* archive) {
    size_t size = sizeof(ShapeMatrix);
    if (archive != nullptr && (shape->flags & 2)) { size += GetMaskMemorySize(archive->masks[shape->maskIndex]); }
    if (shape->matrixCount > 0) { size += shape->matrixCount * sizeof(ShapeMatrix); size += 0x10; }
    size += shape->groupCount * sizeof(Group);
    for (u32 i = 0; i < shape->groupCount; ++i) {
        const ResGroup* group = &shape->groups[i]; size += group->fillCount * sizeof(Path*);
        for (int k = 0; k < group->fillCount; ++k) {
            const ResPath* path = reinterpret_cast<const ResPath*>(group->fills[k]);
            switch (path->kind) {
            case 0: size += sizeof(CurvePath) + path->curveCount * size_t(0x18); break;
            case 1: size += sizeof(EllipsePath);                          // no break: the game counts both here
            case 2: size += sizeof(RectanglePath); break;
            case 3: size += sizeof(StarPath); break;
            default: break;
            }
        }
        const u32 count = CountPaints(group); if (count > 0) { size += count * sizeof(Triangles); }
        if (group->keyCount > 0) { size += group->keyCount * sizeof(size_t); } size += group->keyCount * sizeof(Dash);
    }
    return size;
}
// 0x1182ee0 _ZN2nn4ui2d2vg5Shape12CreateGroupsEv
void Shape::CreateGroups() {
    groups = pathMemory->Create<Group>(groupCount);
    for (u32 i = 0; i < groupCount; ++i) {
        const ResGroup* group = &resGroups[i];
        groups[i].paths = pathMemory->Create<Path*>(group->fillCount);
        for (int k = 0; k < group->fillCount; ++k) { groups[i].paths[k] = CreatePath(reinterpret_cast<const ResPath*>(group->fills[k])); }
        Triangles* triangles = nullptr; int capacity = 0; const int count = CountPaints(group); if (count != 0) { triangles = pathMemory->Create<Triangles>(count); capacity = count; }
        groups[i].triangles = triangles; groups[i].triangleCapacity = capacity;
        size_t* colors = nullptr; if (group->keyCount != 0) { colors = pathMemory->Create<size_t>(group->keyCount); }
        groups[i].colors = colors;
        groups[i].dashes = pathMemory->Create<Dash>(group->keyCount);
        for (int k = 0; k < group->keyCount; ++k) {
            const ResKey* key = resGroups[i].keys[k];
            if (key->kind == 1) { groups[i].dashes[k].resource = reinterpret_cast<const ResStroke*>(key); } else { groups[i].dashes[k].resource = nullptr; }
        }
    }
}
inline float Dot(float32x2_t a, float32x2_t b) { const float32x2_t m = vmul_f32(a, b); return vget_lane_f32(vpadd_f32(m, m), 0); }
struct StrokePoint { util::Float2 position, left, right, direction, nextLeft, nextRight, nextDirection; };      // where two parts of a line meet
inline float32x2_t Load(const util::Float2& v) { return vld1_f32(&v.x); }
inline float Cross(float32x2_t a, float32x2_t b) { const float32x2_t m = vmul_f32(vmul_f32(a, vrev64_f32(b)), float32x2_t{ 1.0f, -1.0f }); return vget_lane_f32(vpadd_f32(m, m), 0); }
// 0x11842e0 _ZN2nn4ui2d2vg5Shape13WriteRoundEndEPPNS_4util6Float2EPPiRKNS1_4DashERKNS1_11StrokePointEb
void Shape::WriteRoundEnd(util::Float2** points, int** indices, const Dash& dash, const StrokePoint& point, bool isLast) {      // a fan of triangles
    const float32x2_t position = vld1_f32(&point.position.x);
    PushIndex(indices, strokePointCount - 1); PushIndex(indices, strokePointCount);
    const int center = strokePointCount; PushPoint(points, position);
    const float32x2_t normal = { -point.direction.y, point.direction.x };
    float angle = acosf(Dot(normal, float32x2_t{ 1.0f, 0.0f }));
    if (Cross(normal, float32x2_t{ 1.0f, 0.0f }) < 0.0f) { angle = util::FloatPi + (util::FloatPi - angle); }
    const float step = util::FloatPi / dash.segmentCount;
    for (int i = 0; i <= dash.segmentCount; ++i) {
        float sine, cosine; SinCosTable(&sine, &cosine, angle);
        const float32x2_t p = { position[0] + dash.radius * cosine, position[1] - dash.radius * sine };
        PushIndex(indices, center); PushIndex(indices, strokePointCount); PushPoint(points, p);
        angle += step;
    }
    if (!isLast) { PushIndex(indices, strokePointCount - 1); PushIndex(indices, strokePointCount); }
}
inline void PathMemory::Initialize(size_t n) { if (n == 0) { return; } size = n; start = static_cast<u8*>(Layout::AllocateMemory(n)); next = start; }
Shape::Shape(PathMemory* memory, const ResLayer* r, const ResArchive* a) : Layer(memory, r, a), resGroups(reinterpret_cast<const ResShape*>(r)->groups), groupCount(reinterpret_cast<const ResShape*>(r)->groupCount) {
    const ResShape* shape = reinterpret_cast<const ResShape*>(r); const int n = shape->matrixCount;
    if (n > 0) { matrixCount = n; resMatrices = shape->matrices; matrices = memory->Create<ShapeMatrix, 16>(n); }
}
struct ResBlock {                                                          // a block of the file, 'VGCP'
    enum { Signature = 0x50434756 };
    static const ResBlock* GetFirst(const util::BinaryFileHeader* file) { return reinterpret_cast<const ResBlock*>(file->GetFirstBlock()); }
    const ResBlock* GetNext() const { return reinterpret_cast<const ResBlock*>(reinterpret_cast<const util::BinaryBlockHeader*>(this)->GetNextBlock()); }
    u32 signature; UNKNOWN(4, 0x10); u32 layerCount; const ResLayer* const* layers;                 // 0x10, 0x18
};
inline size_t GetLayerMemorySize(const ResLayer* layer, const ResArchive* archive) {
    size_t size = sizeof(Matrix4); if (archive != nullptr && (layer->flags & 2)) { size += GetMaskMemorySize(archive->masks[layer->maskIndex]); } return size;
}
// 0x1186430 _ZN2nn4ui2d2vg8Graphics13GetMemorySizeEPKNS1_7ResFileEPKNS1_8ResBlockE
size_t Graphics::GetMemorySize(const ResFile* file, const ResBlock* block) {
    size_t size = 0; const ResArchive* archive = nullptr;
    for (u32 i = 0; i < block->layerCount; ++i) {
        const ResLayer* layer = block->layers[i];
        switch (layer->kind) {
        case 1: case 2: case 3: case 5: size += sizeof(Layer); size += GetLayerMemorySize(layer, archive); break;
        case 0: {
            size += sizeof(Layer); size += GetLayerMemorySize(layer, archive); int index = 0;
            for (const ResBlock* b = ResBlock::GetFirst(file); b != nullptr; b = b->GetNext()) {
                if (b->signature != ResBlock::Signature) { continue; }
                if (index == layer->blockIndex) { size += GetMemorySize(file, b); break; }
                ++index;
            }
            break;
        }
        case 4: size += ResShape::GetMemorySize(reinterpret_cast<const ResShape*>(layer), archive); size += sizeof(Shape); break;
        case 6: archive = reinterpret_cast<const ResArchive*>(layer); break;
        default: break;
        }
    }
    return size;
}
// 0x1185df0 _ZN2nn4ui2d2vg8Graphics12CreateLayersEPNS_3gfx6DeviceEPNS0_6LayoutEPNS1_5LayerEPKNS1_8ResBlockEii
size_t Graphics::CreateLayers(gfx::Device* device, Layout* layout, Layer* parent, const ResBlock* block, int w, int h) {
    Layer** layers = static_cast<Layer**>(__builtin_alloca(block->layerCount * sizeof(Layer*)));
    size_t size = 0; int count = 0; const ResArchive* archive = nullptr;
    for (u32 i = 0; i < block->layerCount; ++i) {
        const ResLayer* resource_ = block->layers[i]; Layer* layer = nullptr;
        switch (resource_->kind) {
        case 1: case 2: case 3: case 5: layer = new (&memory) Layer(&memory, resource_, archive); break;
        case 0: {
            layer = new (&memory) Layer(&memory, resource_, archive); int index = 0;
            for (const ResBlock* b = ResBlock::GetFirst(resource); b != nullptr; b = b->GetNext()) {
                if (b->signature != ResBlock::Signature) { continue; }
                if (index == resource_->blockIndex) { size += CreateLayers(device, layout, layer, b, w, h); break; }
                ++index;
            }
            break;
        }
        case 4: layer = new (&memory) Shape(&memory, resource_, archive); break;
        case 6: archive = reinterpret_cast<const ResArchive*>(resource_); break;
        default: break;
        }
        if (layer != nullptr) { layer->Initialize(device, layout, w, h); const size_t used = layer->GetMemorySize(device); layers[count] = layer; size += used; ++count; }
    }
    for (int i = 0; i < count; ++i) {
        Layer* layer = layers[i]; const int id = layer->resource->parentId;
        if (id < 0) { parent->AddChild(layer); }
        else { for (u32 k = 0; k < block->layerCount; ++k) { if (layers[k]->resource->id == id) { layers[k]->AddChild(layer); break; } } }
    }
    return size;
}
// 0x1186220 _ZN2nn4ui2d2vg8Graphics10InitializeEPmPNS_3gfx6DeviceEPNS0_6LayoutEPNS0_16ResourceAccessorEPKNS1_7ResFileEii
bool Graphics::Initialize(size_t* constantSize, gfx::Device* device, Layout* layout, ResourceAccessor* accessor, const ResFile* file, int w, int h) {
    for (const ResBlock* b = ResBlock::GetFirst(file); b != nullptr; b = b->GetNext()) {
        if (b->signature == ResBlock::Signature) { memory.Initialize(GetMemorySize(file, b) + sizeof(Layer) + sizeof(Matrix4)); break; }
    }
    resource = file; width = w > 0 ? w : static_cast<int>(file->width); height = h > 0 ? h : static_cast<int>(file->height);
    for (const ResBlock* b = ResBlock::GetFirst(file); b != nullptr; b = b->GetNext()) {
        if (b->signature == ResBlock::Signature) {
            root = new (&memory) Layer(&memory, nullptr, nullptr); root->Initialize(device, layout, width, height);
            const size_t size = CreateLayers(device, layout, root, b, width, height); if (constantSize != nullptr) { *constantSize += size; }
            break;
        }
    }
    const int key = 0; const ShaderInfo* info = static_cast<const ShaderInfo*>(accessor->AcquireShader(device, 0x52475456, 1, &key)); shader.Initialize(info);
    return true;
}
// 0x1185c40 _ZN2nn4ui2d2vg8Graphics4CopyERKS2_PNS_3gfx6DeviceEPNS0_6LayoutE
void Graphics::Copy(const Graphics& source, gfx::Device* device, Layout* layout) {
    new (static_cast<void*>(this)) Graphics();
    resource = source.resource; width = source.width; height = source.height;
    const ResBlock* b = ResBlock::GetFirst(resource); memory.Initialize(source.memory.size);
    for (; b != nullptr; b = b->GetNext()) {
        if (b->signature == ResBlock::Signature) { root = new (&memory) Layer(&memory, nullptr, nullptr); root->Initialize(device, layout, width, height); CreateLayers(device, layout, root, b, width, height); break; }
    }
    shader = source.shader;
}
// 0x11812c0 _ZN2nn4ui2d2vg6Shader10InitializeEPKNS0_10ShaderInfoE
void Shader::Initialize(const ShaderInfo* i) {
    info = i;
    for (int n = 0; n < 4; ++n) {
        const int key = n; ShaderSlots& s = slots[n]; s.variation = FindVariation(info->variations, 0x52475456, 1, &key);
        if (s.variation >= 0) {
            s.constants = static_cast<const gfx::detail::Shader*>(info->GetVertexShader(s.variation))->GetInterfaceSlot(0, 3, "uVgConstantBufferVS");
            s.colors = static_cast<const gfx::detail::Shader*>(info->GetPixelShader(s.variation))->GetInterfaceSlot(4, 3, "uVgConstantBufferPS");
            for (int t = 0; t < 3; ++t) { s.textures[t] = info->GetTextureSlots(s.variation)[t]; }
        }
    }
}
// 0x1181620 _ZN2nn4ui2d2vg7MaskSet10InitializeEPNS_3gfx6DeviceEPNS0_6LayoutEiiRKNS1_13ResShapeMasksE
void MaskSet::Initialize(gfx::Device* device, Layout* layout, int width, int height, const ResShapeMasks& r) {
    resources = reinterpret_cast<const ResMask*>(r.masks); const int resourceCount = r.count; count = 0; if (layout == nullptr) { return; }
    count = CountMasks(r); if (count == 0) { return; }
    void* place = memory->Allocate(sizeof(RenderTarget)); texture = reinterpret_cast<MaskTexture*>(place != nullptr ? new (place) RenderTarget() : nullptr);
    ImageInfo info; info.SetFormat(0x201); info.SetAccess(0xa0); info.SetDimension(2); info.SetWidth(width); info.SetHeight(height); info.SetMipCount(1); info.SetArrayLength(1);
    if (!reinterpret_cast<RenderTarget*>(texture)->IsInitialized()) { CreateRenderTarget(reinterpret_cast<RenderTarget*>(texture), device, layout, info, 0); }
    masks = memory->Create<Mask>(count); paths = memory->Create<ResPath>(count);
    int n = 0;
    for (int i = 0; i < resourceCount; ++i) {
        if (resources[i].kind == 0) { continue; }
        paths[n].kind = 0; paths[n].isHidden = 0; paths[n].flags = 1; paths[n].firstKey = 0; paths[n].list = resources[i].list;
        PathMemory* m = memory; const ResPath* resource = &paths[n]; CurvePath* path = new (m) CurvePath(m, resource); path->tolerance = 0.1f; path->Initialize(); masks[n].path = path; ++n;
    }
}
inline float Length(float32x2_t a) { const float32x2_t m = vmul_f32(a, a); return vget_lane_f32(vsqrt_f32(vpadd_f32(m, m)), 0); }
// 0x1183e10 _ZN2nn4ui2d2vg5Shape10WriteMiterEPPNS_4util6Float2EPPiRKNS1_4DashERKNS1_11StrokePointEbif
void Shape::WriteMiter(util::Float2** points, int** indices, const Dash& dash, const StrokePoint& point, bool isLast, int first, float time) {      // a corner with a point
    const float32x2_t direction = Load(point.direction), right = Load(point.right), nextRight = Load(point.nextRight), nextDirection = Load(point.nextDirection), left = Load(point.left), nextLeft = Load(point.nextLeft), position = Load(point.position);
    const float cross = Cross(direction, nextDirection); if (cross != 0.0f) {
    const float32x2_t outer = vadd_f32(left, vmul_n_f32(direction, Cross(vsub_f32(nextLeft, left), nextDirection) / cross));
    const float32x2_t miter = vsub_f32(outer, position); const float limit = dash.resource->miterLimit.Evaluate(time); if (Length(miter) < limit * dash.radius) {
        const float32x2_t inner = vadd_f32(right, vmul_n_f32(direction, Cross(vsub_f32(nextRight, right), nextDirection) / cross));
        PushIndex(indices, strokePointCount - 1); PushIndex(indices, strokePointCount);
        PushIndex(indices, strokePointCount); PushIndex(indices, strokePointCount + 1); PushPoint(points, left); PushPoint(points, position);
        PushIndex(indices, strokePointCount); PushIndex(indices, strokePointCount + 1); PushPoint(points, outer); PushPoint(points, nextLeft);
        PushIndex(indices, strokePointCount - 1); PushIndex(indices, strokePointCount);
        PushIndex(indices, strokePointCount); PushIndex(indices, strokePointCount + 1); PushPoint(points, nextRight); PushPoint(points, inner);
        PushIndex(indices, strokePointCount); PushIndex(indices, strokePointCount + 1); PushPoint(points, position); PushPoint(points, right);
        if (!isLast) { PushIndex(indices, strokePointCount - 1); PushIndex(indices, strokePointCount); }
    } else if (isLast) { PushIndex(indices, first); PushIndex(indices, first + 1); }
    }
}
inline float32x2_t Normalize(float32x2_t a) {
    const float32x2_t m = vmul_f32(a, a), square = vpadd_f32(m, m);
    if (vget_lane_f32(vsqrt_f32(square), 0) < 1.0f / 4096.0f) { return vdup_n_f32(0.0f); }
    float32x2_t r = vrsqrte_f32(square); r = vmul_f32(r, vrsqrts_f32(r, vmul_f32(square, r))); r = vmul_f32(r, vrsqrts_f32(r, vmul_f32(square, r)));
    return vreinterpret_f32_u32(vand_u32(vreinterpret_u32_f32(vmul_f32(a, r)), vmvn_u32(vceq_f32(square, vdup_n_f32(0.0f)))));
}
inline float32x2_t Side(float32x2_t direction) { return float32x2_t{ -direction[1], direction[0] }; }
// 0x1184560 _ZN2nn4ui2d2vg5Shape11WriteStrokeEPPNS_4util6Float2EPPiRKNS1_4DashEPKNS1_10StrokePartEibf
void Shape::WriteStroke(util::Float2** points, int** indices, const Dash& dash, const StrokePart* parts, int count, bool isClosed, float time) {
    if (dash.radius <= 0.0f || dash.resource == nullptr) { return; }
    const int first = strokePointCount;
    for (int i = 0; i < count; ++i) {
        const StrokePart& part = parts[i]; const StrokePart& next = parts[i + 1 == count ? 0 : i + 1]; if (part.isHidden) { continue; }
        const float32x2_t start = Load(part.position), end = Load(next.position), corner = Load(part.points[0]);
        float32x2_t direction = Normalize(vsub_f32(corner, start));
        PushIndex(indices, strokePointCount); PushIndex(indices, strokePointCount + 1);
        float32x2_t side = Side(direction), offset = vmul_n_f32(side, dash.radius), left = vadd_f32(start, offset), right = vsub_f32(start, offset); PushPoint(points, left); PushPoint(points, right);
        for (u32 k = 0; k < part.pointCount; ++k) {
            PushIndex(indices, strokePointCount); PushIndex(indices, strokePointCount + 1);
            if (k == part.pointCount - 1) {
                if (part.pointCount >= 2u) { const float32x2_t p = Load(part.points[k]); direction = Normalize(vsub_f32(p, Load(part.points[part.pointCount - 2]))); side = Side(direction); offset = vmul_n_f32(side, dash.radius); left = vadd_f32(p, offset); right = vsub_f32(p, offset); }
                else { offset = vmul_n_f32(side, dash.radius); left = vadd_f32(corner, offset); right = vsub_f32(corner, offset); }
            } else { const float32x2_t p = Load(part.points[k]); direction = Normalize(vsub_f32(Load(part.points[k + 1]), p)); side = Side(direction); offset = vmul_n_f32(side, dash.radius); left = vadd_f32(p, offset); right = vsub_f32(p, offset); }
            PushPoint(points, left); PushPoint(points, right);
        }
        StrokePoint point; point.position = next.position; point.left = { left[0], left[1] }; point.right = { right[0], right[1] }; point.direction = { direction[0], direction[1] };
        const float32x2_t nextDirection = Normalize(vsub_f32(Load(next.points[0]), end)); const float32x2_t nextSide = vmul_n_f32(Side(nextDirection), dash.radius); vst1_f32(&point.nextLeft.x, vadd_f32(end, nextSide)); vst1_f32(&point.nextRight.x, vsub_f32(end, nextSide)); vst1_f32(&point.nextDirection.x, nextDirection);
        if ((i < count - 1 || isClosed) && dash.resource != nullptr) {
            switch (dash.resource->join) { case 0: WriteMiter(points, indices, dash, point, i == count - 1, first, time); break; case 1: WriteRoundEnd(points, indices, dash, point, i == count - 1); break; default: break; }
        }
    }
    if (dash.resource != nullptr && dash.resource->join == 2) { *(*indices)++ = first; *(*indices)++ = first + 1; strokeIndexCount += 2; }
}
// OPEN 0x1184e20 _ZN2nn4ui2d2vg5Shape15UpdateConstantsEfRNS0_8DrawInfoERKNS1_7Matrix4E: all there; k * 8 is worked out once for both arrays in the game (as in Count), and the reservation of the points has other registers
void Shape::UpdateConstants(float time, DrawInfo& info, const Matrix4& view) {
    int points_ = 0, indices_ = 0, strokePoints_ = 0, strokeIndices_ = 0; u32 maxCount = 0;
    for (u32 i = 0; i < groupCount; ++i) {
        const ResGroup* group = &resGroups[i];
        for (size_t k = 0; k < group->fillCount; ++k) { const ResFill* fill = group->fills[k]; if (fill->allFlags == 0 || (fill->isHidden & 1)) { continue; } const u32 count = groups[i].paths[k]->GetContourCount(); maxCount = maxCount < count ? count : maxCount; }
    }
    Count(&points_, &indices_, &strokePoints_, &strokeIndices_);
    if (points_ == 0 && strokePoints_ == 0) { return; }
    PathPoints parts; ReservePoints(&parts, info, points_, indices_, strokePoints_, strokeIndices_, strokePoints_ == 0 ? 0 : maxCount * sizeof(StrokePart));
    pointCount = 0; indexCount = 0; points = parts.points.offset; indices = parts.indices.offset; strokePointCount = 0; strokeIndexCount = 0; strokePoints = parts.strokePoints.offset; strokeIndices = parts.strokeIndices.offset;
    for (u32 i = 0; i < groupCount; ++i) {
        const ResGroup* group = &resGroups[i]; if (group->fillCount == 0 || group->keyCount == 0 || opacity <= 0.0f) { continue; }
        UpdateGroup(info, view, i, group, time);
        int count = 0;
        for (size_t k = 0; k < group->fillCount; ++k) {
            const ResFill* fill = group->fills[k]; if (fill->allFlags == 0 || (fill->isHidden & 1)) { continue; }
            Path* path = groups[i].paths[k]; const int start = indexCount; float from = 0.0f, to = 1.0f; GetRange(&from, &to, group, fill, time); if (to - from < 0.001f) { continue; }
            path->SetRange(from, to); const int partCount = path->Write(&parts.points, &pointCount, &parts.indices, &indexCount, parts.scratch);
            for (size_t m = fill->firstKey; m < group->keyCount; ++m) {
                const ResKey* key = group->keys[m]; if (key->flags & 1) { continue; }
                switch (key->kind) {
                case 0:
                    if (fill->flags & 1) { Triangles* t = &const_cast<Triangles*>(groups[i].triangles)[count]; t->kind = 0; t->start = start; t->count = indexCount - start; t->colors = groups[i].colors[m]; ++count; }
                    break;
                case 1:
                    if (fill->flags & 2) {
                        const int strokeStart = strokeIndexCount; const Dash* dash = &groups[i].dashes[m]; const StrokePart* scratch = reinterpret_cast<const StrokePart*>(parts.scratch);
                        WriteStroke(reinterpret_cast<util::Float2**>(&parts.strokePoints.address), reinterpret_cast<int**>(&parts.strokeIndices.address), *dash, scratch, partCount, path->IsClosed() && !path->IsCut(), time);
                        Triangles* t = &const_cast<Triangles*>(groups[i].triangles)[count]; t->kind = key->kind; t->start = strokeStart; t->count = strokeIndexCount - strokeStart; t->colors = groups[i].colors[m]; ++count;
                    }
                    break;
                default: break;
                }
            }
        }
        groups[i].triangleCount = count;
    }
}
} } }
