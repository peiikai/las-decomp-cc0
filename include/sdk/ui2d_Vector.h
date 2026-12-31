// The outlines of the vector graphics behind nn::ui2d::VectorTexture. All names are guesses.
#pragma once
#include "sdk/ui2d.h"
namespace nn { namespace ui2d { namespace vg {
struct StrokePart { util::Float2 position; const util::Float2* points; u32 pointCount; bool isHidden; };       // 0x18 bytes: from a point over others to the next part
struct PathPoint { util::Float2 start, end, position; };              // the inner points of the Bezier curves from the last and to the next point, and the point
struct BufferPart { u8* address; size_t offset; }; struct PathPoints { BufferPart points, indices, strokePoints, strokeIndices; u8* scratch; };      // 0x48 bytes
class Path {                                                               // makes the points of one outline
public:
    static void* operator new(size_t size, PathMemory* memory) noexcept { u8* p = memory->next; memory->next = p + size; return p; }
    static void operator delete(void*) {}
    Path(PathMemory* m, const void* r) : start(0.0f), end(1.0f), length(0.0f), isAnimated(false), memory(m) { (void)r; }
    virtual ~Path(); virtual void Initialize(); virtual void Finalize(); virtual void Calculate(float time, DrawInfo& info); virtual int GetContourCount() const; virtual int GetSegmentCount(int contour) const; virtual int GetPointCount() const;
    virtual bool IsClosed() const; virtual bool IsCut() const; virtual void SetRange(float start, float end); virtual int Write(BufferPart* points, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch); virtual int GetDirection() const;     // 0x40, 0x48, 0x50, 0x58, 0x60
    int Cut(float32x2_t* points, int* count, StrokePart* parts, int* partCount);      // 0x117f260
    float start, end, length; bool isAnimated; PathMemory* memory;    // 8, 0xc, 0x10, 0x14, 0x18
};
struct ResPathCurves { Curve c[6]; }; struct ResCurveList { u32 count; const ResPathCurves* curves; };                                      // 0x60 bytes
struct ResPath { u8 kind, isHidden; u16 firstKey, flags; UNKNOWN(6, 0x14); int starKind; union { struct { u32 curveCount; const ResPathCurves* curves; }; ResCurveList list; }; const Curve& GetCurve(int offset) const { return *reinterpret_cast<const Curve*>(reinterpret_cast<const u8*>(this) + offset); } u16 Count(int offset) const { return *reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(this) + offset); } };        // 0, 0x18, 0x20; curves of the other kinds from 0x38 or 0x50 on
class CurvePath : public Path { public:
    CurvePath(PathMemory* m, const ResPath* r) : Path(m, r), resource(r), points(nullptr), tolerance(0.1f) {
        for (u32 i = 0; i < r->curveCount; ++i) { const ResPathCurves& x = r->curves[i]; if (x.c[0].count >= 2 || x.c[1].count >= 2 || x.c[2].count >= 2 || x.c[3].count >= 2 || x.c[4].count >= 2 || x.c[5].count >= 2) { isAnimated = true; break; } }
    }
    ~CurvePath() override; void Initialize() override; void Finalize() override; void Calculate(float time, DrawInfo& info) override; int GetContourCount() const override; int GetSegmentCount(int contour) const override; int GetPointCount() const override; bool IsClosed() const override; bool IsCut() const override; int Write(BufferPart* points, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) override; int GetDirection() const override;
    const ResPath* resource; PathPoint* points; float tolerance; };                                   // 0x20, 0x28, 0x30
class EllipsePath : public Path { public:
    EllipsePath(PathMemory* m, const ResPath* r) : Path(m, r), resource(r), x(0.0f), y(0.0f), width(1.0f), height(1.0f) { if (r->Count(0x38) >= 2 || r->Count(0x48) >= 2) { isAnimated = true; } }
    ~EllipsePath() override; void Initialize() override; void Finalize() override; void Calculate(float time, DrawInfo& info) override; int GetContourCount() const override; int GetSegmentCount(int contour) const override; int GetPointCount() const override; bool IsClosed() const override; bool IsCut() const override; int Write(BufferPart* points, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) override; int GetDirection() const override;
    const ResPath* resource; float x, y, width, height; };
class RectanglePath : public Path { public:
    RectanglePath(PathMemory* m, const ResPath* r) : Path(m, r), resource(r), x(0.0f), y(0.0f), radius(0.0f) { width = 1.0f; height = 1.0f; if (r->Count(0x38) >= 2 || r->Count(0x48) >= 2 || r->Count(0x58) >= 2) { isAnimated = true; } }
    ~RectanglePath() override; void Initialize() override; void Finalize() override; void Calculate(float time, DrawInfo& info) override; int GetContourCount() const override; int GetSegmentCount(int contour) const override; int GetPointCount() const override; bool IsClosed() const override; bool IsCut() const override; int Write(BufferPart* points, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) override; int GetDirection() const override;
    float GetRadius(float w, float h) const { float r = radius; r = r > w ? w : r; return r > h ? h : r; } util::Float2 GetCorner(bool isRight, bool isLow) const { const float w = width * 0.5f, h = height * 0.5f, r = GetRadius(w, h); util::Float2 p; p.x = isRight ? x + (w - r) : x - (w - r); p.y = isLow ? y + (h - r) : y - (h - r); return p; }
    void WriteCorners(float32x2_t** points, int* count) const; const ResPath* resource; float x, y, width, height, radius; };
class StarPath : public Path { public:
    StarPath(PathMemory* m, const ResPath* r) : Path(m, r), resource(r), points(nullptr), segmentCount(0), tolerance(0.1f) { if (r->Count(0x50) >= 2 || r->Count(0x60) >= 2 || r->Count(0x70) >= 2 || r->Count(0x80) >= 2 || r->Count(0x90) >= 2) { isAnimated = true; } }
    ~StarPath() override; void Initialize() override; void Finalize() override; void Calculate(float time, DrawInfo& info) override; int GetContourCount() const override; int GetSegmentCount(int contour) const override; int GetPointCount() const override; bool IsClosed() const override; bool IsCut() const override; int Write(BufferPart* points, int* pointCount, BufferPart* indices, int* indexCount, u8* scratch) override; int GetDirection() const override;
    const ResPath* resource; PathPoint* points; int segmentCount; float tolerance; };
inline void SinCosTable(float* sine, float* cosine, float radians) {
    const u32 angle = static_cast<u32>(static_cast<s64>(radians * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatPi)));
    const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f;
    *sine = sample->sin + sample->sinStep * rate; *cosine = sample->cos + sample->cosStep * rate;
}
} } }
