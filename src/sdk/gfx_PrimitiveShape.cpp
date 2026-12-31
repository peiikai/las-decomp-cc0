// nn::gfx::util: vertices and indices for simple bodies. The class names are known from the type information of the program, member and method names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn {
namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
#ifndef NN_UNEXPECTED_DEFAULT
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
#endif
namespace util { extern const float FloatPi; }
namespace gfx { namespace util {
enum PrimitiveShapeFormat { PrimitiveShapeFormat_Pos = 1, PrimitiveShapeFormat_Normal = 2, PrimitiveShapeFormat_Uv = 4 };
enum PrimitiveTopology { PrimitiveTopology_LineList = 1, PrimitiveTopology_LineStrip = 2, PrimitiveTopology_TriangleList = 3 }; enum IndexFormat { IndexFormat_Uint16 = 1, IndexFormat_Uint32 = 2 };
class PrimitiveShape {
public:
    PrimitiveShape(int format, int topology);
    virtual ~PrimitiveShape();
    virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize) = 0;
protected:
    PrimitiveShape(int format, int topology, int) : indexBuffer(nullptr), vertexBuffer(nullptr), format(format), indexFormat(IndexFormat_Uint32), topology(topology), vertexCount(0), indexCount(0), vertexBufferSize(0), indexBufferSize(0) {}
    size_t GetStride() const { size_t size = 0; if (format & PrimitiveShapeFormat_Pos) { size += 0xc; } if (format & PrimitiveShapeFormat_Normal) { size += 0xc; } if (format & PrimitiveShapeFormat_Uv) { size += 8; } return size; }
    void SetVertexCount(int count) { vertexCount = count; } void SetIndexCount(int count) { if (count < 0x10000) { indexFormat = IndexFormat_Uint16; } else { indexFormat = IndexFormat_Uint32; } indexCount = count; }
    void SetBufferSize() { vertexBufferSize = GetStride() * vertexCount; indexBufferSize = sizeof(u32) * indexCount; }
    bool Has(int mask) const { return (format & mask) != 0; }
    static float* Put(float* p, float x, float y, float z) { p[0] = x; p[1] = y; p[2] = z; return p + 3; } static float* Put(float* p, const float* v, float scale) { p[0] = v[0] * scale; p[1] = v[1] * scale; p[2] = v[2] * scale; return p + 3; } static float* Put(float* p, const float* v) { p[0] = v[0]; p[1] = v[1]; p[2] = v[2]; return p + 3; }
    static float* Put(float* p, float x, float y) { p[0] = x; p[1] = y; return p + 2; }
    int FloatCount() const { int count = Has(PrimitiveShapeFormat_Pos) ? 3 : 0; if (Has(PrimitiveShapeFormat_Normal)) { count += 3; } if (Has(PrimitiveShapeFormat_Uv)) { count += 2; } return count; }
    void* indexBuffer; void* vertexBuffer; int format, indexFormat, topology, vertexCount, indexCount; size_t vertexBufferSize, indexBufferSize;       // 8, 0x10, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x30, 0x38
};
namespace {
struct SinCos { float sin, cos; };
inline SinCos GetSinCos(float radian) {
    const u32 angle = static_cast<u32>(static_cast<s64>(radian * (static_cast<float>(nn::util::detail::AngleIndexHalfRound) / nn::util::detail::FloatPi))); const nn::util::detail::SinCosSample* sample = &nn::util::detail::SinCosSampleTable[angle >> 24];
    const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; SinCos out; out.sin = sample->sin + sample->sinStep * rate; out.cos = sample->cos + sample->cosStep * rate; return out;
}
inline SinCos GetCosSin(float radian) {       // the same, the cosine first
    const u32 angle = static_cast<u32>(static_cast<s64>(radian * (static_cast<float>(nn::util::detail::AngleIndexHalfRound) / nn::util::detail::FloatPi))); const nn::util::detail::SinCosSample* sample = &nn::util::detail::SinCosSampleTable[angle >> 24];
    const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; SinCos out; out.cos = sample->cos + sample->cosStep * rate; out.sin = sample->sin + sample->sinStep * rate; return out;
}
inline float GetSin(float radian) {
    const u32 angle = static_cast<u32>(static_cast<s64>(radian * (static_cast<float>(nn::util::detail::AngleIndexHalfRound) / nn::util::detail::FloatPi))); const nn::util::detail::SinCosSample* sample = &nn::util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; return sample->sin + sample->sinStep * rate;
}
inline float ToRadian(float degree) { return nn::util::detail::FloatPi / nn::util::detail::FloatDegree180 * degree; }
const float g_BoxCorners[8][3] = { { 1.0f, 1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f }, { -1.0f, -1.0f, -1.0f }, { -1.0f, 1.0f, -1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, -1.0f, 1.0f }, { -1.0f, -1.0f, 1.0f }, { -1.0f, 1.0f, 1.0f } };
const float g_BoxNormals[6][3] = { { 0.0f, 0.0f, -1.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } };
const int g_BoxFaces[6][4] = { { 0, 1, 2, 3 }, { 3, 2, 6, 7 }, { 7, 6, 5, 4 }, { 4, 5, 1, 0 }, { 1, 5, 6, 2 }, { 4, 0, 3, 7 } };
const float g_BoxUvs[4][2] = { { 0.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f } };
const float g_QuadCorners[4][3] = { { -1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f }, { -1.0f, -1.0f, 0.0f }, { 1.0f, -1.0f, 0.0f } }; const float g_QuadUvs[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f } };
}
// 0x1148ab0 _ZN2nn3gfx4util14PrimitiveShapeC2Eii
PrimitiveShape::PrimitiveShape(int format, int topology) : indexBuffer(nullptr), vertexBuffer(nullptr), format(format), indexFormat(IndexFormat_Uint32), topology(topology), vertexCount(0), indexCount(0), vertexBufferSize(0), indexBufferSize(0) {}
#define CALCULATE_INDEX() switch (indexFormat) { case IndexFormat_Uint16: CalculateIndex<u16>(); break; case IndexFormat_Uint32: CalculateIndex<u32>(); break; default: NN_UNEXPECTED_DEFAULT; }
// ---- ball
class SphereShape : public PrimitiveShape {
public:
    SphereShape(int format, int topology, int slices, int stacks); virtual ~SphereShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex(); int slices, stacks;       // 0x40, 0x44
};
// 0x1148c40 _ZN2nn3gfx4util11SphereShapeC2Eiiii
SphereShape::SphereShape(int format, int topology, int slices, int stacks) : PrimitiveShape(format, topology, 0), slices(slices), stacks(stacks) {
    SetVertexCount((stacks + 1) * (slices + 1)); int count = 0; switch (topology) { case PrimitiveTopology_LineList: count = slices * (stacks * 2 - 1) * 2; break; case PrimitiveTopology_TriangleList: count = ((stacks - 2) * (slices * 2) + slices * 2) * 3; break; } SetIndexCount(count); SetBufferSize();
}
// 0x1148d20 _ZN2nn3gfx4util11SphereShape15CalculateVertexEv
float* SphereShape::CalculateVertex() {
    float* p = static_cast<float*>(vertexBuffer);
    for (int j = 0; j <= stacks; ++j) {
        const float v = static_cast<float>(j) / static_cast<float>(stacks); const float angle = v * nn::util::detail::FloatPi; const float y = nn::util::CosEst(angle), radius = nn::util::SinEst(angle);
        const int count = slices; for (int i = 0; i <= count; ++i) {
            const float number = static_cast<float>(i); float turn = -(nn::util::detail::Float2Pi * (number / static_cast<float>(slices))); if (i == slices) { turn = 0.0f; } const float c = nn::util::CosEst(turn), s = nn::util::SinEst(turn);
            if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, radius * c, y, radius * s); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, radius * c, y, radius * s); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, number / static_cast<float>(slices), v); }
        }
    }
    return p;
}
// 0x1149010 _ZN2nn3gfx4util11SphereShape9CalculateEPvmS3_m
void SphereShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
// 0x1149080 _ZN2nn3gfx4util11SphereShape14CalculateIndexItEEvv
// 0x1149320 _ZN2nn3gfx4util11SphereShape14CalculateIndexIjEEvv
template <class T> void SphereShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer); int n = 0;
    if (topology == PrimitiveTopology_TriangleList) {
        for (int i = 0; i < slices; ++i) { out[n * 3] = i; out[n * 3 + 1] = i + slices + 1; out[n * 3 + 2] = i + slices + 2; ++n; }
        int j = 1;
        for (; j < stacks - 1; ++j) for (int i = 0; i < slices; ++i) {
            out[n * 3] = j * (slices + 1) + i; out[n * 3 + 1] = j * (slices + 1) + slices + i + 2; out[n * 3 + 2] = j * (slices + 1) + i + 1; ++n;
            out[n * 3] = j * (slices + 1) + i; out[n * 3 + 1] = j * (slices + 1) + slices + i + 1; out[n * 3 + 2] = j * (slices + 1) + slices + i + 2; ++n;
        }
        for (int i = 0; i < slices; ++i) { out[n * 3] = j * (slices + 1) + i; out[n * 3 + 1] = j * (slices + 1) + slices + i + 1; out[n * 3 + 2] = j * (slices + 1) + i + 1; ++n; }
    } else if (topology == PrimitiveTopology_LineList) {
        const int count = slices + 1;
        for (int i = 0; i < slices; ++i) for (int j = 0; j < stacks; ++j) { out[n++] = i + j * count; out[n++] = i + (j + 1) * count; }
        for (int j = 1; j < stacks; ++j) { const int row = j * (slices + 1); for (int i = 0; i < slices; ++i) { out[n++] = row + i; out[n++] = row + i + 1; } }
    }
}
// ---- disc
class CircleShape : public PrimitiveShape {
public:
    CircleShape(int format, int topology, int slices); virtual ~CircleShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex(); int slices;
};
// 0x11495c0 _ZN2nn3gfx4util11CircleShapeC2Eiii
CircleShape::CircleShape(int format, int topology, int slices) : PrimitiveShape(format, topology, 0), slices(slices) { SetVertexCount(slices + 1); int count = 0; if (topology == PrimitiveTopology_LineStrip) { count = slices + 1; } else if (topology == PrimitiveTopology_TriangleList) { count = slices * 3; } SetIndexCount(count); SetBufferSize(); }
// 0x1149680 _ZN2nn3gfx4util11CircleShape15CalculateVertexEv
float* CircleShape::CalculateVertex() {
    float* p = static_cast<float*>(vertexBuffer);
    for (int i = 0; i < slices; ++i) {
        const SinCos a = GetCosSin(ToRadian(360.0f) * static_cast<float>(i) / static_cast<float>(slices)); if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, a.cos, a.sin, 0.0f); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, 0.0f, 0.0f, 1.0f); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, a.cos * 0.5f + 0.5f, 1.0f - (a.sin * 0.5f + 0.5f)); }
    }
    if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, 0.0f, 0.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, 0.0f, 0.0f, 1.0f); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, 0.5f, 0.5f); }
    return p;
}
template <class T> inline void CircleShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer);
    if (topology == PrimitiveTopology_LineStrip) { for (int i = 0; i < indexCount; ++i) { out[i] = i % slices; } }
    else if (topology == PrimitiveTopology_TriangleList) { for (int i = 0; i < slices; ++i) { out[i * 3] = i; out[i * 3 + 1] = (i + 1) % slices; out[i * 3 + 2] = slices; } }
}
// 0x1149800 _ZN2nn3gfx4util11CircleShape9CalculateEPvmS3_m
void CircleShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
// ---- box
class CubeShape : public PrimitiveShape {
public:
    CubeShape(int format, int topology); virtual ~CubeShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex();
};
// 0x1149980 _ZN2nn3gfx4util9CubeShapeC2Eii
CubeShape::CubeShape(int format, int topology) : PrimitiveShape(format, topology, 0) { const int vertices = topology == PrimitiveTopology_LineList ? 8 : topology == PrimitiveTopology_TriangleList ? 24 : 0, indices = topology == PrimitiveTopology_LineList ? 48 : topology == PrimitiveTopology_TriangleList ? 36 : 0; SetVertexCount(vertices); SetIndexCount(indices); SetBufferSize(); }
// 0x1149a10 _ZN2nn3gfx4util9CubeShape15CalculateVertexEv
float* CubeShape::CalculateVertex() {
    float* p = static_cast<float*>(vertexBuffer);
    if (topology == PrimitiveTopology_LineList) { for (int i = 0; i < 8; ++i) { p = Put(p, g_BoxCorners[i], 0.5f); } }
    else {
        for (int i = 0; i < 6; ++i) for (int k = 0; k < 4; ++k) {
            const float* corner = g_BoxCorners[g_BoxFaces[i][k]]; if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, corner, 0.5f); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, g_BoxNormals[i]); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, g_BoxUvs[k][0], g_BoxUvs[k][1]); }
        }
    }
    return p;
}
// 0x1149c70 _ZN2nn3gfx4util9CubeShape9CalculateEPvmS3_m
void CubeShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
// 0x1149ce0 _ZN2nn3gfx4util9CubeShape14CalculateIndexItEEvv
// 0x114a1c0 _ZN2nn3gfx4util9CubeShape14CalculateIndexIjEEvv
template <class T> void CubeShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer); int n = 0;
    if (topology == PrimitiveTopology_LineList) { for (int i = 0; i < 6; ++i) for (int k = 0; k < 4; ++k) { out[n++] = g_BoxFaces[i][k]; out[n++] = g_BoxFaces[i][(k + 1) % 4]; } }
    else if (topology == PrimitiveTopology_TriangleList) { for (int i = 0; i < 6; ++i) { out[n++] = i * 4; out[n++] = i * 4 + 1; out[n++] = i * 4 + 2; out[n++] = i * 4; out[n++] = i * 4 + 2; out[n++] = i * 4 + 3; } }
}
// ---- square
class QuadShape : public PrimitiveShape {
public:
    QuadShape(int format, int topology); virtual ~QuadShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex();
};
// 0x114a6a0 _ZN2nn3gfx4util9QuadShapeC2Eii
QuadShape::QuadShape(int format, int topology) : PrimitiveShape(format, topology, 0) { int indices = 0; if (topology == PrimitiveTopology_LineStrip) { indices = 5; } else if (topology == PrimitiveTopology_TriangleList) { indices = 6; } SetVertexCount(4); SetIndexCount(indices); SetBufferSize(); }
// 0x114a720 _ZN2nn3gfx4util9QuadShape15CalculateVertexEv
float* QuadShape::CalculateVertex() {
    float* p = static_cast<float*>(vertexBuffer);
    if (topology == PrimitiveTopology_LineStrip) { for (int i = 0; i < 4; ++i) { p = Put(p, g_QuadCorners[i][0], g_QuadCorners[i][1], g_QuadCorners[i][2]); } }
    else { for (int i = 0; i < 4; ++i) { if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, g_QuadCorners[i][0], g_QuadCorners[i][1], g_QuadCorners[i][2]); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, 0.0f, 0.0f, 1.0f); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, g_QuadUvs[i][0], g_QuadUvs[i][1]); } } }
    return p;
}
template <class T> inline void QuadShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer);
    if (topology == PrimitiveTopology_LineStrip) { out[0] = 0; out[1] = 1; out[2] = 3; out[3] = 2; out[4] = 0; } else if (topology == PrimitiveTopology_TriangleList) { out[0] = 0; out[1] = 2; out[2] = 1; out[3] = 1; out[4] = 2; out[5] = 3; }
}
// 0x114a8a0 _ZN2nn3gfx4util9QuadShape9CalculateEPvmS3_m
void QuadShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
// ---- half of a ball
class HemiSphereShape : public PrimitiveShape {
public:
    HemiSphereShape(int format, int topology, int slices); virtual ~HemiSphereShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex(); int slices;
};
// 0x114a9a0 _ZN2nn3gfx4util15HemiSphereShapeC2Eiii
HemiSphereShape::HemiSphereShape(int format, int topology, int slices) : PrimitiveShape(format, topology, 0), slices(slices) { const int stacks = slices / 2; SetVertexCount(stacks * slices + 1); SetIndexCount((stacks * 6 - 3) * slices); SetBufferSize(); }
// OPEN 0x114aa40 _ZN2nn3gfx4util15HemiSphereShape15CalculateVertexEv: 9 words, pi and the count of rings have changed registers, one product the other way round
float* HemiSphereShape::CalculateVertex() {
    float* p = static_cast<float*>(vertexBuffer); if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, 0.0f, 1.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, 0.0f, 1.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, 0.0f, 1.0f); }
    const int stacks = slices / 2;
    for (int j = 0; j < stacks; ++j) for (int i = 0; i < slices; ++i) {
        const float down = nn::util::detail::FloatPi * 0.5f * static_cast<float>(j + 1) / static_cast<float>(stacks); const SinCos a = GetSinCos(nn::util::FloatPi * static_cast<float>((i + 1) * 2) / static_cast<float>(slices)); const float y = GetSin(nn::util::detail::FloatPi * 0.5f + down), radius = nn::util::SinEst(down), x = a.sin * radius, z = a.cos * radius;
        if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, x, y, z); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, x, y, z); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, static_cast<float>(i) / static_cast<float>(slices), static_cast<float>(j) / static_cast<float>(stacks - 1)); }
    }
    return p;
}
// 0x114ae00 _ZN2nn3gfx4util15HemiSphereShape9CalculateEPvmS3_m
void HemiSphereShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
// 0x114ae70 _ZN2nn3gfx4util15HemiSphereShape14CalculateIndexItEEvv
// 0x114b000 _ZN2nn3gfx4util15HemiSphereShape14CalculateIndexIjEEvv
template <class T> void HemiSphereShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer); int n = 0;
    for (int i = 0; i < slices; ++i) { out[n++] = i + 2 == slices ? slices : (i + 2) % slices; out[n++] = 0; out[n++] = i % slices + 1; }
    const int topology = this->topology, stacks = slices / 2;
    for (int j = 0; j < stacks - 1; ++j) for (int i = 0; i < slices; ++i) {
        const int a = slices * j + i + 1, b = slices * j + (i + 1) % slices + 1, c = slices * (j + 1) + i + 1, d = slices * (j + 1) + (i + 1) % slices + 1;
        if (topology == PrimitiveTopology_LineList) { out[n] = a; out[n + 1] = b; out[n + 2] = b; out[n + 3] = d; out[n + 4] = c; out[n + 5] = d; } else if (topology == PrimitiveTopology_TriangleList) { out[n] = a; out[n + 1] = c; out[n + 2] = b; out[n + 3] = b; out[n + 4] = c; out[n + 5] = d; }
        n += 6;
    }
}
// ---- tube
class PipeShape : public PrimitiveShape {
public:
    PipeShape(int format, int topology, u32 slices); virtual ~PipeShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex(); u32 slices;
};
// 0x114b180 _ZN2nn3gfx4util9PipeShapeC2Eiij
PipeShape::PipeShape(int format, int topology, u32 slices) : PrimitiveShape(format, topology, 0), slices(slices) { SetVertexCount(slices * 2); SetIndexCount(slices * 6); SetBufferSize(); }
#define SIDE_VERTICES() \
    for (int i = 0; i < static_cast<int>(slices); ++i) { \
        const SinCos a = GetSinCos(nn::util::FloatPi * static_cast<float>((i + 1) * 2) / static_cast<float>(static_cast<int>(slices))); \
        if (Has(PrimitiveShapeFormat_Pos)) { Put(p + n, a.sin, 0.0f, a.cos); n += 3; } if (Has(PrimitiveShapeFormat_Normal)) { Put(p + n, a.sin, 0.0f, a.cos); n += 3; } if (Has(PrimitiveShapeFormat_Uv)) { Put(p + n, a.cos * 0.5f + 0.5f, 1.0f); n += 2; } \
        int m = (i + slices) * count; if (Has(PrimitiveShapeFormat_Pos)) { Put(p + m, a.sin, 1.0f, a.cos); m += 3; } if (Has(PrimitiveShapeFormat_Normal)) { Put(p + m, a.sin, 0.0f, a.cos); m += 3; } if (Has(PrimitiveShapeFormat_Uv)) { Put(p + m, a.cos * 0.5f + 0.5f, 0.0f); } \
    }
// 0x114b210 _ZN2nn3gfx4util9PipeShape15CalculateVertexEv
float* PipeShape::CalculateVertex() { float* p = static_cast<float*>(vertexBuffer); const int count = FloatCount(); int n = 0; SIDE_VERTICES(); return p + vertexBufferSize; }
template <class T> inline void PipeShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer); const int topology = this->topology;
    for (u32 i = 0; i < slices; ++i) {
        const u32 next = (i + 1) % slices, end = (i + slices) % vertexCount, nextEnd = next + slices;
        if (topology == PrimitiveTopology_LineList) { out[i * 6] = i; out[i * 6 + 1] = next; out[i * 6 + 2] = end; out[i * 6 + 3] = nextEnd; out[i * 6 + 4] = end; out[i * 6 + 5] = i; }
        else if (topology == PrimitiveTopology_TriangleList) { out[i * 6] = i; out[i * 6 + 1] = end; out[i * 6 + 2] = next; out[i * 6 + 3] = next; out[i * 6 + 4] = end; out[i * 6 + 5] = nextEnd; }
    }
}
// 0x114b3e0 _ZN2nn3gfx4util9PipeShape9CalculateEPvmS3_m
void PipeShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
// ---- tube with two lids
class CylinderShape : public PrimitiveShape {
public:
    CylinderShape(int format, int topology, u32 slices); virtual ~CylinderShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex(); u32 slices;
};
// 0x114b610 _ZN2nn3gfx4util13CylinderShapeC2Eiij
CylinderShape::CylinderShape(int format, int topology, u32 slices) : PrimitiveShape(format, topology, 0), slices(slices) { SetVertexCount(slices * 4 + 2); int count = 0; if (topology == PrimitiveTopology_LineList) { count = slices * 18; } else if (topology == PrimitiveTopology_TriangleList) { count = slices * 12; } SetIndexCount(count); SetBufferSize(); }
// 0x114b6d0 _ZN2nn3gfx4util13CylinderShape15CalculateVertexEv
float* CylinderShape::CalculateVertex() {
    float* p = static_cast<float*>(vertexBuffer); const int count = FloatCount(); int n = 0; SIDE_VERTICES();
    int bottom = slices * 2 * count, top = (slices * 3 + 1) * count;
    for (int i = 0; i < static_cast<int>(slices); ++i) {
        const SinCos a = GetSinCos(nn::util::FloatPi * static_cast<float>((i + 1) * 2) / static_cast<float>(static_cast<int>(slices)));
        if (Has(PrimitiveShapeFormat_Pos)) { Put(p + bottom, a.sin, 0.0f, a.cos); bottom += 3; } if (Has(PrimitiveShapeFormat_Normal)) { Put(p + bottom, a.sin, -1.0f, a.cos); bottom += 3; } if (Has(PrimitiveShapeFormat_Uv)) { { const float u = a.cos * 0.5f + 0.5f, v = 1.0f - (a.sin * 0.5f + 0.5f); Put(p + bottom, u, v); } bottom += 2; }
        if (Has(PrimitiveShapeFormat_Pos)) { Put(p + top, a.sin, 1.0f, a.cos); top += 3; } if (Has(PrimitiveShapeFormat_Normal)) { Put(p + top, a.sin, 0.0f, a.cos); top += 3; } if (Has(PrimitiveShapeFormat_Uv)) { { const float u = a.cos * 0.5f + 0.5f, v = 1.0f - (a.sin * 0.5f + 0.5f); Put(p + top, u, v); } top += 2; }
    }
    if (Has(PrimitiveShapeFormat_Pos)) { Put(p + bottom, 0.0f, 0.0f, 0.0f); bottom += 3; } if (Has(PrimitiveShapeFormat_Normal)) { Put(p + bottom, 0.0f, -1.0f, 0.0f); bottom += 3; } if (Has(PrimitiveShapeFormat_Uv)) { Put(p + bottom, 0.5f, 0.5f); }
    if (Has(PrimitiveShapeFormat_Pos)) { Put(p + top, 0.0f, 1.0f, 0.0f); top += 3; } if (Has(PrimitiveShapeFormat_Normal)) { Put(p + top, 0.0f, 1.0f, 0.0f); top += 3; } if (Has(PrimitiveShapeFormat_Uv)) { Put(p + top, 0.5f, 0.5f); }
    return p + vertexBufferSize;
}
// 0x114bae0 _ZN2nn3gfx4util13CylinderShape9CalculateEPvmS3_m
void CylinderShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
// OPEN 0x114bb50 _ZN2nn3gfx4util13CylinderShape14CalculateIndexItEEvv: the start of the second lid is calculated twice in the original, registers of both lids
// OPEN 0x114beb0 _ZN2nn3gfx4util13CylinderShape14CalculateIndexIjEEvv: as 0x114bb50
template <class T> void CylinderShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer); const int topology = this->topology; const u32 square = slices * slices;       // the end of the side is taken modulo slices * slices, not slices * 2
    for (u32 i = 0; i < slices; ++i) {
        const u32 next = (i + 1) % slices, end = (i + slices) % square, nextEnd = next + slices;
        if (topology == PrimitiveTopology_LineList) { out[i * 6] = i; out[i * 6 + 1] = next; out[i * 6 + 2] = end; out[i * 6 + 3] = nextEnd; out[i * 6 + 4] = end; out[i * 6 + 5] = i; }
        else if (topology == PrimitiveTopology_TriangleList) { out[i * 6] = i; out[i * 6 + 1] = end; out[i * 6 + 2] = next; out[i * 6 + 3] = next; out[i * 6 + 4] = end; out[i * 6 + 5] = nextEnd; }
    }
    u32 base = slices * 2;
    for (u32 i = 0; i < slices; ++i) {
        const u32 center = base + slices, first = base + i, second = (i + 1) % slices + base;
        if (topology == PrimitiveTopology_LineList) { out[slices * 6 + i * 6] = center; out[slices * 6 + i * 6 + 1] = first; out[slices * 6 + i * 6 + 2] = center; out[slices * 6 + i * 6 + 3] = second; out[slices * 6 + i * 6 + 4] = first; out[slices * 6 + i * 6 + 5] = second; }
        else if (topology == PrimitiveTopology_TriangleList) { out[slices * 6 + i * 3] = center; out[slices * 6 + i * 3 + 1] = first; out[slices * 6 + i * 3 + 2] = second; }
    }
    base += slices + 1;
    for (u32 i = 0; i < slices; ++i) {
        const u32 center = base + slices, first = base + i, second = (i + 1) % slices + base;
        if (topology == PrimitiveTopology_LineList) { out[slices * 12 + i * 6] = center; out[slices * 12 + i * 6 + 1] = first; out[slices * 12 + i * 6 + 2] = center; out[slices * 12 + i * 6 + 3] = second; out[slices * 12 + i * 6 + 4] = first; out[slices * 12 + i * 6 + 5] = second; }
        else if (topology == PrimitiveTopology_TriangleList) { out[slices * 9 + i * 3] = second; out[slices * 9 + i * 3 + 1] = first; out[slices * 9 + i * 3 + 2] = center; }
    }
}
// ---- cone
class ConeShape : public PrimitiveShape {
public:
    ConeShape(int format, int topology, int slices); virtual ~ConeShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
private:
    float* CalculateVertex(); template <class T> void CalculateIndex(); int slices;
};
// 0x114c210 _ZN2nn3gfx4util9ConeShapeC2Eiii
ConeShape::ConeShape(int format, int topology, int slices) : PrimitiveShape(format, topology, 0), slices(slices) { SetVertexCount(slices * 2 + 2); int count = 0; switch (topology) { case PrimitiveTopology_LineList: count = slices * 4; break; case PrimitiveTopology_TriangleList: count = slices * 6; break; } SetIndexCount(count); SetBufferSize(); }
// 0x114c2d0 _ZN2nn3gfx4util9ConeShape15CalculateVertexEv
float* ConeShape::CalculateVertex() {
    float* p = static_cast<float*>(vertexBuffer);
    for (int i = 0; i < slices; ++i) { const SinCos a = GetCosSin(ToRadian(360.0f) / static_cast<float>(slices) * static_cast<float>(i)); if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, a.cos, 0.0f, a.sin); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, 0.0f, -1.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, a.cos * 0.5f + 0.5f, 1.0f); } }
    if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, 0.0f, 0.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, 0.0f, -1.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, 0.5f, 1.0f); }
    for (int i = 0; i < slices; ++i) { const SinCos a = GetCosSin(ToRadian(360.0f) / static_cast<float>(slices) * static_cast<float>(i)); if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, a.cos, 0.0f, a.sin); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, a.cos, 0.0f, a.sin); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, a.cos * 0.5f + 0.5f, 1.0f); } }
    if (Has(PrimitiveShapeFormat_Pos)) { p = Put(p, 0.0f, 1.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Normal)) { p = Put(p, 0.0f, 1.0f, 0.0f); } if (Has(PrimitiveShapeFormat_Uv)) { p = Put(p, 0.5f, 0.0f); }
    return p;
}
// 0x114c5e0 _ZN2nn3gfx4util9ConeShape9CalculateEPvmS3_m
void ConeShape::Calculate(void* vertexBuffer, size_t, void* indexBuffer, size_t) { this->vertexBuffer = vertexBuffer; CalculateVertex(); this->indexBuffer = indexBuffer; CALCULATE_INDEX(); }
template <class T> inline void Set(T* out, int index, int value) { out[index] = value; }
// OPEN 0x114c650 _ZN2nn3gfx4util9ConeShape14CalculateIndexItEEvv: 15 lines, registers and order of the second loop
// OPEN 0x114c7b0 _ZN2nn3gfx4util9ConeShape14CalculateIndexIjEEvv: as 0x114c650
template <class T> void ConeShape::CalculateIndex() {
    T* out = static_cast<T*>(indexBuffer); const int topology = this->topology;
    for (int i = 0; i < slices; ++i) {
        if (topology == PrimitiveTopology_LineList) { out[i * 2] = i; out[i * 2 + 1] = (i + 1) % slices; }
        else if (topology == PrimitiveTopology_TriangleList) { out[i * 3] = (i + 1) % slices; out[i * 3 + 1] = slices; out[i * 3 + 2] = i; }
    }
    for (int i = 0; i < slices; ++i) {
        if (topology == PrimitiveTopology_LineList) { out[slices * 2 + i * 2] = i; out[slices * 2 + i * 2 + 1] = slices * 2 + 1; }
        else if (topology == PrimitiveTopology_TriangleList) { Set(out, slices * 3 + i * 3, slices + 1 + i); Set(out, slices * 3 + i * 3 + 1, slices * 2 + 1); Set(out, slices * 3 + i * 3 + 2, slices + 1 + (i + 1) % slices); }
    }
}
} } }
