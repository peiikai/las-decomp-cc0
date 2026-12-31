// nn::ui2d::RoundRectShape: a rectangle with round corners, four fans and up to three rectangles. Table 0x1c85588; the class name is in the type information, the other names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d_Picture.h"
extern "C" { float cosf(float x); float sinf(float x); }
namespace nn {
namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
namespace util { extern const float FloatPi; }
namespace ui2d {
inline size_t GetIndexSize(int format) { switch (format) { case 1: return 2; case 2: return 4; default: return 1; } }
// 0x1175060 _ZN2nn4ui2d14RoundRectShapeC2Eiiffi
RoundRectShape::RoundRectShape(int format, int topology, float width, float height, int count) : PrimitiveShape(format, topology), width(width * 2.0f), height(height * 2.0f), count(count) {
    SetVertexCount(this->count * 4 + 0x14); SetIndexCount(this->count * 12 + 0x12); SetVertexBufferSize(GetStride() * GetVertexCount()); SetIndexBufferSize(GetIndexSize(GetIndexFormat()) * GetIndexCount());
}
RoundRectShape::~RoundRectShape() {}
void RoundRectShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) {
    SetVertexBuffer(vertexBuffer); CalculateVertex(); SetIndexBuffer(indexBuffer);
    switch (GetIndexFormat()) { case 1: CalculateIndex<u16>(); break; case 2: CalculateIndex<u32>(); break; default: nn::detail::UnexpectedDefaultImpl("", "", 0); }
}
template <class T> inline T* PutIndex(T* p, int a, int b, int c) { p[0] = static_cast<T>(a); p[1] = static_cast<T>(b); p[2] = static_cast<T>(c); return p + 3; }
template <class T> inline T* PutFan(T* p, int base, int points) { for (int i = 0; i < points; ++i) { if (i != 0) { p = PutIndex(p, base, base + i, base + i + 1); } } return p; }
// 0x1175da0 _ZN2nn4ui2d14RoundRectShape14CalculateIndexItEEvv
// 0x1175f50 _ZN2nn4ui2d14RoundRectShape14CalculateIndexIjEEvv
template <class T> void RoundRectShape::CalculateIndex() {
    T* p = static_cast<T*>(GetIndexBuffer()); const float x = (width > 1.0f ? 1.0f : width) * 2.0f, y = (height > 1.0f ? 1.0f : height) * 2.0f;
    const u32 points = count + 1;
    for (int corner = 0; corner < 4; ++corner) { const int first = corner * (points + 1); for (u32 i = 0; i < points; ++i) { if (i != 0) { p = PutIndex(p, first, first + i, first + i + 1); } } }
    int base = 4 * (points + 1);
    if (x < 2.0f) { p[0] = static_cast<T>(base + 0); p[1] = static_cast<T>(base + 2); p[2] = static_cast<T>(base + 3); p[3] = static_cast<T>(base + 0); p[4] = static_cast<T>(base + 3); p[5] = static_cast<T>(base + 1); p[6] = static_cast<T>(base + 4); p[7] = static_cast<T>(base + 7); p[8] = static_cast<T>(base + 6); p[9] = static_cast<T>(base + 4); p[10] = static_cast<T>(base + 5); p[11] = static_cast<T>(base + 7); p += 12; base += 8; }
    if (y < 2.0f) { p[0] = static_cast<T>(base + 0); p[1] = static_cast<T>(base + 1); p[2] = static_cast<T>(base + 2); p[3] = static_cast<T>(base + 0); p[4] = static_cast<T>(base + 2); p[5] = static_cast<T>(base + 3); p += 6; }
}
inline float* PutPoint(const RoundRectShape* shape, float* p, float x, float y) {
    if (shape->GetFormat() & gfx::util::PrimitiveShapeFormat_Pos) { p[0] = x; p[1] = y; p[2] = 0.0f; p += 3; }
    if (shape->GetFormat() & gfx::util::PrimitiveShapeFormat_Uv) { p[0] = x * 0.5f + 0.5f; p[1] = 1.0f - (y * 0.5f + 0.5f); p += 2; }
    return p;
}
// 0x1175290 _ZN2nn4ui2d14RoundRectShape15CalculateVertexEv
float* RoundRectShape::CalculateVertex() {
    float* p = static_cast<float*>(GetVertexBuffer()); const float x = width > 1.0f ? 1.0f : width, y = height > 1.0f ? 1.0f : height; const u32 points = count + 1; const float left = 1.0f - x, up = 1.0f - y;
    const float sx[4] = { 1.0f, -1.0f, -1.0f, 1.0f }, sy[4] = { 1.0f, 1.0f, -1.0f, -1.0f };
    for (int corner = 0; corner < 4; ++corner) {
        p = PutPoint(this, p, left * sx[corner], up * sy[corner]); float angle = 0.0f;
        for (u32 i = 0; i < points; ++i) { const float c = cosf(angle), s = sinf(angle); const float px = left + x * c, py = up + y * s; p = PutPoint(this, p, px * sx[corner], py * sy[corner]); angle += util::FloatPi * 0.5f * (1.0f / static_cast<float>(static_cast<u32>(count))); }
    }
    if (x * 2.0f < 2.0f) { for (int corner = 0; corner < 4; ++corner) { p = PutPoint(this, p, left * sx[corner], sy[corner]); p = PutPoint(this, p, left * sx[corner], up * sy[corner]); } }
    if (y * 2.0f < 2.0f) { for (int corner = 0; corner < 4; ++corner) { p = PutPoint(this, p, sx[corner], up * sy[corner]); } }
    return p;
}
} }  // namespace nn::ui2d
