// The outlines of the vector graphics behind nn::ui2d::VectorTexture: curves, ellipses, rectangles and stars, cut into short lines.
// There is no name in the game for any of this, all names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
#include "sdk/ui2d_Vector.h"
#include <math.h>
namespace nn { namespace util { extern const float FloatPi; } namespace ui2d {
int GetSegmentCountMax(const float32x2_t* points, float tolerance);        // 0x117edf0
int SplitBezier(const float32x2_t* p0, const float32x2_t* p1, const float32x2_t* p2, const float32x2_t* p3, float32x2_t** out, u32 count, float tolerance);      // 0x117efa0
namespace vg {
inline float32x2_t Load(const util::Float2& v) { return vld1_f32(&v.x); }
inline float Distance(const util::Float2& a, const util::Float2& b) { const float x = a.x - b.x, y = a.y - b.y; return sqrtf(x * x + y * y); }
inline void PushPoint(float32x2_t** points, int* count, float32x2_t p) { vst1_lane_f32(reinterpret_cast<float*>(*points), p, 0); vst1_lane_f32(reinterpret_cast<float*>(*points) + 1, p, 1); ++*points; ++*count; }
inline void PushPoint(float32x2_t** points, int* count, float x, float y) { reinterpret_cast<util::Float2*>(*points)->x = x; reinterpret_cast<util::Float2*>(*points)->y = y; ++*points; ++*count; }
inline void PushIndex(int** indices, int* count, int value) { **indices = value; ++*indices; ++*count; }
inline float32x2_t** Points(BufferPart* part) { return reinterpret_cast<float32x2_t**>(&part->address); }
inline void SetPart(StrokePart* part, const util::Float2& position, const float32x2_t* points, int count) { part->position = position; part->points = reinterpret_cast<const util::Float2*>(points); part->pointCount = count; part->isHidden = false; }
inline int GetArcCount(float radius) { const float angle = acosf(-2.0f / radius + 1.0f); return angle > 0.0f ? static_cast<int>(util::FloatPi / angle) + 1 : 1; }
inline void SetPart(StrokePart* part, float32x2_t position, const float32x2_t* points, int count) { part->position.x = position[0]; part->position.y = position[1]; part->points = reinterpret_cast<const util::Float2*>(points); part->pointCount = count; part->isHidden = false; }
template <class T> inline void GetControls(float32x2_t* o0, float32x2_t* o1, float32x2_t* o2, float32x2_t* o3, const T* path, int i) {
    const PathPoint* points = path->points; const int n = path->GetContourCount();
const PathPoint& a = points[i]; const PathPoint& b = points[(i + 1) % n]; const float x = a.position.x, y = a.position.y; *o0 = float32x2_t{ x, y }; *o1 = float32x2_t{ x + a.end.x, y + a.end.y }; const float z = b.position.x, w = b.position.y; *o3 = float32x2_t{ z, w }; *o2 = float32x2_t{ z + b.start.x, w + b.start.y };
}
template <class T> inline void GetControls(float32x2_t* o0, float32x2_t* o1, float32x2_t* o2, float32x2_t* o3, const T* path, int i, float32x2_t* first, float32x2_t* last) {
    const PathPoint* points = path->points; const int n = path->GetContourCount();
const PathPoint& a = points[i]; const PathPoint& b = points[(i + 1) % n]; const float x = a.position.x, y = a.position.y; *first = float32x2_t{ x, y }; *o0 = *first; *o1 = float32x2_t{ x + a.end.x, y + a.end.y }; const float z = b.position.x, w = b.position.y; *last = float32x2_t{ z, w }; *o3 = *last; *o2 = float32x2_t{ z + b.start.x, w + b.start.y };
}
inline void WriteFill(int** out, int* indexCount, int from, int n, u16 flags) { for (int i = 0; i < n; ++i) { if (flags & 1) { PushIndex(out, indexCount, from); PushIndex(out, indexCount, from + i); PushIndex(out, indexCount, from + i + 1); } } }
template <class T> inline void WriteTriangles(T* path, float32x2_t* start, int first, int* count, StrokePart* parts, int* partCount, BufferPart* points, int* pointCount, BufferPart* indices, int* indexCount) {
    int n = *count, from = first;
    if (path->IsCut()) { int cut = path->Cut(start, count, parts, partCount); cut = cut < 0 ? 0 : cut; from = first + cut; n = *count - cut; }
    WriteFill(reinterpret_cast<int**>(&indices->address), indexCount, from, n, path->resource->flags);
    *Points(points) = start + (*count + 1); *pointCount = first + (*count + 1);
}
inline float32x2_t LerpA(float32x2_t a, float32x2_t b, float t) { return vadd_f32(a, vmul_n_f32(vsub_f32(b, a), t)); }
// OPEN 0x117f260 _ZN2nn4ui2d2vg4Path3CutEP13__Float32x2_tPiPNS1_10StrokePartES5_: 56 lines, how the loop index and the last written point are formed
int Path::Cut(float32x2_t* points_, int* count, StrokePart* parts, int* partCount) {
    util::Float2* points = reinterpret_cast<util::Float2*>(points_); const float a = start, b = end; const int n = *count - (IsClosed() ? 0 : 1);
    if (length == 0.0f) { for (int i = 0; i < n; ++i) { length += Distance(points[i], points[i + 1]); } }
    const float from = a * length, to = b * length; float position = 0.0f, rate = 0.0f; int first = -1;
    for (int i = 0; i < n; ++i) {
        const float distance = Distance(points[i], points[i + 1]), next = position + distance;
        if (first < 0 && next >= from) { first = i; rate = (from - position) / distance; }
        if (next >= to) {
            const float last = (to - (next - distance)) / distance; float32x2_t r;
            if (i == first) { const util::Float2 a = points[first], b = points[first + 1]; r = LerpA(Load(a), Load(b), rate); const float32x2_t t = LerpA(Load(a), Load(b), last); vst1_lane_f32(&points[first].x, r, 0); vst1_lane_f32(&points[first].y, r, 1); vst1_lane_f32(&points[first + 1].x, t, 0); vst1_lane_f32(&points[first + 1].y, t, 1); }
            else { const util::Float2 a = points[first]; r = LerpA(Load(a), Load(points[first + 1]), rate); vst1_lane_f32(&points[first].x, r, 0); vst1_lane_f32(&points[first].y, r, 1); r = LerpA(Load(points[i]), Load(points[i + 1]), last); vst1_lane_f32(&points[i + 1].x, r, 0); vst1_lane_f32(&points[i + 1].y, r, 1); }
            *count = i + 1; int parts_ = *partCount, sum = 0;
            for (int k = 0; k < parts_; ++k) {
                StrokePart* part = &parts[k]; const int n = part->pointCount, partEnd = sum + n, skip = first - sum;
                if (first >= sum && partEnd > first) { part->position = points[first]; part->pointCount = n - skip; part->points += skip; }
                if (partEnd <= first) { *reinterpret_cast<u8*>(&part->isHidden) = 1; }
                if (partEnd > i) { part->pointCount = part->pointCount - partEnd + (i + 1); parts_ = k + 1; break; }
                sum = partEnd;
            }
            *partCount = parts_; break;
        }
        position = next;
    }
    return first;
}
// 0x117f560 _ZN2nn4ui2d2vg9CurvePath10InitializeEv
void CurvePath::Initialize() { points = memory->Create<PathPoint>(resource->curveCount); }
// 0x117f5d0 _ZN2nn4ui2d2vg9CurvePath9CalculateEfRNS0_8DrawInfoE
void CurvePath::Calculate(float time, DrawInfo& info) {
    for (u32 i = 0; i < resource->curveCount; ++i) {
        const ResPathCurves* c = &resource->curves[i]; points[i].start.x = c->c[0].Evaluate(time); points[i].start.y = c->c[1].Evaluate(time); points[i].end.x = c->c[2].Evaluate(time);
        points[i].end.y = c->c[3].Evaluate(time); points[i].position.x = c->c[4].Evaluate(time); points[i].position.y = c->c[5].Evaluate(time);
    }
    if (isAnimated) { length = 0.0f; }
}
// 0x117f6f0 _ZNK2nn4ui2d2vg9CurvePath15GetSegmentCountEi
int CurvePath::GetSegmentCount(int contour) const {
    float32x2_t c[4]; GetControls(&c[0], &c[1], &c[2], &c[3], this, contour); return GetSegmentCountMax(c, tolerance);
}
// 0x117f810 _ZN2nn4ui2d2vg9CurvePath5WriteEPNS1_10BufferPartEPiS4_S5_Ph
int CurvePath::Write(BufferPart* out, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) {
    const int first = *pointCount; float32x2_t* const begin = *Points(out); StrokePart* parts = reinterpret_cast<StrokePart*>(scratch); int partCount = 0, count = 0;
    PushPoint(Points(out), pointCount, Load(points[0].position));
    for (u32 i = 0; i < resource->curveCount; ++i) {
        float32x2_t c[4], start, end; GetControls(&c[0], &c[1], &c[2], &c[3], this, i, &start, &end);
        if (!IsClosed() && i == resource->curveCount - 1) { c[1] = start; c[2] = end; }
        const int segments = GetSegmentCountMax(c, tolerance); const float32x2_t* at = *Points(out); const int written = SplitBezier(&c[0], &c[1], &c[2], &c[3], Points(out), segments, tolerance * tolerance);
        if ((i < resource->curveCount - 1 || IsClosed()) && (resource->flags & 2)) { SetPart(&parts[partCount], c[0], at, written); ++partCount; }
        count += written;
    }
    WriteTriangles(this, begin, first, &count, parts, &partCount, out, pointCount, indices, indexCount); return partCount;
}
// 0x117fb90 _ZN2nn4ui2d2vg11EllipsePath9CalculateEfRNS0_8DrawInfoE
void EllipsePath::Calculate(float time, DrawInfo& info) {
    width = resource->GetCurve(0x38).Evaluate(time); height = resource->GetCurve(0x48).Evaluate(time); x = resource->GetCurve(0x18).Evaluate(time); y = resource->GetCurve(0x28).Evaluate(time); if (isAnimated) { length = 0.0f; }
}
// 0x117fc80 _ZN2nn4ui2d2vg11EllipsePath5WriteEPNS1_10BufferPartEPiS4_S5_Ph
int EllipsePath::Write(BufferPart* out, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) {
    const int first = *pointCount; float32x2_t* const begin = *Points(out); StrokePart* parts = reinterpret_cast<StrokePart*>(scratch); int partCount = 0;
    const u32 n = GetSegmentCount(0); const float32x2_t* at = *Points(out); const float step = (util::FloatPi + util::FloatPi) / n; float angle = util::FloatPi * 0.5f; float32x2_t start = vdup_n_f32(0.0f);
    for (u32 i = 0; i < n + 1; ++i) {
        float sine, cosine; SinCosTable(&sine, &cosine, angle); const float32x2_t p = { x + width * cosine * 0.5f, y - height * sine * 0.5f }; if (i == 0) { start = p; }
        PushPoint(Points(out), pointCount, p[0], p[1]); angle -= step;
    }
    if (resource->flags & 2) { SetPart(&parts[0], start, at + 1, n); partCount = 1; }
    int count = n; WriteTriangles(this, begin, first, &count, parts, &partCount, out, pointCount, indices, indexCount); return partCount;
}
// 0x117ff80 _ZN2nn4ui2d2vg13RectanglePath9CalculateEfRNS0_8DrawInfoE
void RectanglePath::Calculate(float time, DrawInfo& info) {
    width = resource->GetCurve(0x38).Evaluate(time); height = resource->GetCurve(0x48).Evaluate(time); x = resource->GetCurve(0x18).Evaluate(time); y = resource->GetCurve(0x28).Evaluate(time); radius = resource->GetCurve(0x58).Evaluate(time); if (isAnimated) { length = 0.0f; }
}
inline void Set(util::Float2* v, float x, float y) { v->x = x; v->y = y; }
inline u32 ToIndex(float radians) { return static_cast<u32>(static_cast<s64>(radians * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatPi))); }
inline float CosTable(float radians) { const u32 a = ToIndex(radians); const util::detail::SinCosSample* s = &util::detail::SinCosSampleTable[a >> 24]; return s->cos + s->cosStep * (static_cast<float>(a & 0xffffff) / 16777216.0f); }
inline float SinTable(float radians) { const u32 a = ToIndex(radians); const util::detail::SinCosSample* s = &util::detail::SinCosSampleTable[a >> 24]; return s->sin + s->sinStep * (static_cast<float>(a & 0xffffff) / 16777216.0f); }
// OPEN 0x1180130 _ZNK2nn4ui2d2vg13RectanglePath12WriteCornersEPP13__Float32x2_tPi: 75 lines, order of the constants and registers in the corner loop
void RectanglePath::WriteCorners(float32x2_t** points, int* count) const {
    const float32x2_t* begin = *points; const float r = GetRadius(width * 0.5f, height * 0.5f); const u32 n = GetArcCount(r);
    const float quarter = util::FloatPi * 0.5f, step = quarter / n;
    for (int i = 0; i < 4; ++i) {
        util::Float2 signs[4]; Set(&signs[0], 1.0f, -1.0f); Set(&signs[1], -1.0f, -1.0f); Set(&signs[2], -1.0f, 1.0f); Set(&signs[3], 1.0f, 1.0f);
        const float inner = GetRadius(width * 0.5f, height * 0.5f), w = width * 0.5f, h = height * 0.5f;
        const util::Float2 sign = signs[i];
        const util::Float2 center = { x, y };
        bool hasLast = true; if ((i % 2 == 0 && radius * 2.0f > width) || (i % 2 == 1 && radius * 2.0f > height)) { hasLast = false; }
        const float cx = center.x + sign.x * (w - inner), cy = center.y + sign.y * (h - inner); float angle = quarter * i;
        for (u32 k = 0; k < n + 1; ++k) { if (k < n || hasLast) { PushPoint(points, count, cx + r * CosTable(angle), cy - r * SinTable(angle)); } angle += step; }
    }
    PushPoint(points, count, begin[0]);
}
// OPEN 0x1180400 _ZN2nn4ui2d2vg13RectanglePath5WriteEPNS1_10BufferPartEPiS4_S5_Ph: 12 lines, registers of the first corner and one stp at the last part
int RectanglePath::Write(BufferPart* out, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) {
    const int first = *pointCount; float32x2_t* const begin = *Points(out); StrokePart* parts = reinterpret_cast<StrokePart*>(scratch); int partCount = 0, n;
    if (radius > 0.0f) {
        WriteCorners(Points(out), pointCount); n = *pointCount - first;
        if (resource->flags & 2) { SetPart(&parts[0], begin[0], begin + 1, n - 1); partCount = 1; }
    } else {
        const float32x2_t* at; int k = 0;
        const float w = width * 0.5f, h = height * 0.5f, r = GetRadius(w, h), cx = x, cy = y, dx = w - r, dy = h - r; const util::Float2 p0 = { cx + dx, cy - dy }; PushPoint(Points(out), pointCount, p0.x, p0.y);
        at = *Points(out); const util::Float2 p1 = GetCorner(false, false); PushPoint(Points(out), pointCount, p1.x, p1.y);
        if (resource->flags & 2) { SetPart(&parts[k], p0, at, 1); ++k; }
        at = *Points(out); const util::Float2 p2 = GetCorner(false, true); PushPoint(Points(out), pointCount, p2.x, p2.y);
        if (resource->flags & 2) { SetPart(&parts[k], p1, at, 1); ++k; }
        at = *Points(out); const util::Float2 p3 = GetCorner(true, true); PushPoint(Points(out), pointCount, p3.x, p3.y);
        if (resource->flags & 2) { SetPart(&parts[k], p2, at, 1); ++k; }
        at = *Points(out); const util::Float2 p4 = GetCorner(true, false); PushPoint(Points(out), pointCount, p4.x, p4.y);
        if (resource->flags & 2) { SetPart(&parts[k], p3, at, 1); ++k; }
        partCount = k; n = *pointCount - first;
    }
    int count = n - 1; WriteTriangles(this, begin, first, &count, parts, &partCount, out, pointCount, indices, indexCount); return partCount;
}
inline float Length(float32x2_t v) { const float32x2_t square = vmul_f32(v, v); return vget_lane_f32(vsqrt_f32(vpadd_f32(square, square)), 0); }
inline float32x2_t Normalize(float32x2_t v) {
    const float32x2_t squares = vmul_f32(v, v), square = vpadd_f32(squares, squares);
    if (vget_lane_f32(vsqrt_f32(square), 0) < 1.0f / 4096.0f) { return vdup_n_f32(0.0f); }
    float32x2_t r = vrsqrte_f32(square); r = vmul_f32(r, vrsqrts_f32(r, vmul_f32(square, r))); r = vmul_f32(r, vrsqrts_f32(r, vmul_f32(square, r)));
    return vreinterpret_f32_u32(vand_u32(vreinterpret_u32_f32(vmul_f32(v, r)), vmvn_u32(vceq_f32(square, vdup_n_f32(0.0f)))));
}
inline void Store(util::Float2* out, float32x2_t v) { out->x = v[0]; out->y = v[1]; }
inline float32x2_t Polar(float radius, float angle) { float sine, cosine; SinCosTable(&sine, &cosine, angle); return float32x2_t{ radius * cosine, -(radius * sine) }; }
inline float32x2_t Side(float32x2_t v) { return Normalize(float32x2_t{ -v[1], v[0] }); }
template <class T> inline T* Align(void* p) { return reinterpret_cast<T*>((reinterpret_cast<uintptr_t>(p) + 7) & ~static_cast<uintptr_t>(7)); }
inline void* Reserve(DrawInfo& info, size_t size) { ConstantBuffer* constants = info.constants; u8* const base = constants->mapped; const size_t offset = constants->AllocateFromEnd(size); return base + offset; }
// OPEN 0x11808a0 _ZN2nn4ui2d2vg8StarPath9CalculateEfRNS0_8DrawInfoE: 3 lines, place of the copy of info and the operand order of one fmul
void StarPath::Calculate(float time, DrawInfo& info) {
    const float count = resource->GetCurve(0x50).Evaluate(time), outer = resource->GetCurve(0x60).Evaluate(time), outerRound = resource->GetCurve(0x70).Evaluate(time), inner = resource->GetCurve(0x80).Evaluate(time), innerRound = resource->GetCurve(0x90).Evaluate(time);
    const float x = resource->GetCurve(0x20).Evaluate(time), y = resource->GetCurve(0x30).Evaluate(time), rotation = resource->GetCurve(0x40).Evaluate(time); const bool isStar = resource->starKind == 0; const int n = static_cast<int>(count), total = isStar ? n * 2 : n;
    void* memory_ = Reserve(info, total * sizeof(PathPoint) + 8); segmentCount = total; points = Align<PathPoint>(memory_);
    const float from = util::FloatPi * 0.5f - rotation * (util::detail::FloatPi / util::detail::FloatDegree180), step = -(util::FloatPi * 2.0f / n);
    const float outerRate = outerRound * 0.275f, innerRate = innerRound * 0.25f;
    for (int i = 0; i < n; ++i) {
        const float angle = from + step * i, nextAngle = from + step * ((i + 1) % n);
        float s0, c0, s1, c1; SinCosTable(&s0, &c0, angle); SinCosTable(&s1, &c1, nextAngle); const float ax = outer * c0, ay = outer * s0, bx = outer * c1, by = outer * s1; const float32x2_t a = { ax, -ay }, b = { bx, -by }; const float length = Length(vsub_f32(b, a));
        if (!isStar) {
            const float32x2_t p = vmul_n_f32(Side(a), -(outerRate * length)), q = vmul_n_f32(Side(b), outerRate * length);
            PathPoint& point = points[i]; Store(&point.position, a); Store(&point.end, p); Store(&points[(i + 1) % n].start, q);
        } else {
            float s2, c2; SinCosTable(&s2, &c2, angle + step * 0.5f); const float cx = inner * c2, cy = inner * s2; const float32x2_t c = { cx, -cy }; const float innerLength = Length(vsub_f32(c, a));
            const float32x2_t p = vmul_n_f32(Side(a), -(outerRate * length)), q = vmul_n_f32(Normalize(float32x2_t{ cy, cx }), innerRate * innerLength);
            PathPoint& point = points[i * 2]; Store(&point.position, a); Store(&point.end, p); Store(&points[(i * 2 + 1) % segmentCount].start, q);
            const float32x2_t r = vmul_n_f32(Side(c), -(innerRate * innerLength)), t = vmul_n_f32(Normalize(float32x2_t{ by, bx }), outerRate * length);
            PathPoint& middle = points[(i * 2 + 1) % segmentCount]; Store(&middle.position, c); Store(&middle.end, r); Store(&points[(i * 2 + 2) % segmentCount].start, t);
        }
    }
    for (int i = 0; i < segmentCount; ++i) { points[i].position.x += x; points[i].position.y += y; }
    if (isAnimated) { this->length = 0.0f; }
}
// 0x1180fe0 _ZN2nn4ui2d2vg8StarPath5WriteEPNS1_10BufferPartEPiS4_S5_Ph
int StarPath::Write(BufferPart* out, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) {
    const int first = *pointCount; float32x2_t* const begin = *Points(out); StrokePart* parts = reinterpret_cast<StrokePart*>(scratch); int partCount = 0, count = 0;
    PushPoint(Points(out), pointCount, Load(points[0].position));
    for (u32 i = 0; i < static_cast<u32>(GetContourCount()); ++i) {
        float32x2_t c[4]; GetControls(&c[0], &c[1], &c[2], &c[3], this, i);
        const int segments = GetSegmentCountMax(c, tolerance); const float32x2_t* at = *Points(out); const int written = SplitBezier(&c[0], &c[1], &c[2], &c[3], Points(out), segments, tolerance * tolerance);
        if (resource->flags & 2) { SetPart(&parts[partCount], c[0], at, written); ++partCount; }
        count += written;
    }
    WriteTriangles(this, begin, first, &count, parts, &partCount, out, pointCount, indices, indexCount); points = nullptr; return partCount;
}
} } }
