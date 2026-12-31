// nn::vfx: the tables of random directions. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
void* AllocateStaticMemory(size_t size, size_t alignment);                 // 0x1193ce0
extern util::Vector3fType *g_RandomVectors, *g_RandomNormals;              // 0x1c95b90 and 0x1c95b88 point to them
struct XorShift {                                                          // Marsaglia's generator with 128 bits
    XorShift() : x(0x178EAB2C), y(0xE318145E), z(0x45F0CDB4), w(0x720A056D) {}
    u32 GetU32() { const u32 t = x ^ (x << 11); x = y; y = z; z = w; w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)); return w; }
    float GetFloat() { union { u32 bits; float value; } u; u.bits = 0x3f800000 | GetU32() >> 9; return u.value - 1.0f; }
    float GetSigned() { return GetFloat() * 2.0f - 1.0f; }
    u32 y, z, w, x;
};
inline float32x4_t Normalize(float32x4_t v) {
    const float32x4_t s = vmulq_f32(v, v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum);
    const float32x4_t length = vcombine_f32(sum, sum); float32x4_t e = vrsqrteq_f32(length);
    e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length))); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length)));
    return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(vmulq_f32(v, e)), vmvnq_u32(vceqzq_f32(length))));
}
// 0x1199850 _ZN2nn3vfx6detail22InitializeRandomTablesEv
void InitializeRandomTables() {
    enum { Count = 512 };
    g_RandomVectors = static_cast<util::Vector3fType*>(AllocateStaticMemory(Count * sizeof(util::Vector3fType), 128)); g_RandomNormals = static_cast<util::Vector3fType*>(AllocateStaticMemory(Count * sizeof(util::Vector3fType), 128));
    util::Vector3fType *vectors = g_RandomVectors, *normals = g_RandomNormals; memset(vectors, 0, Count * sizeof(util::Vector3fType)); memset(normals, 0, Count * sizeof(util::Vector3fType));
    XorShift random;
    for (int i = 0; i < Count; ++i) {
        util::Vector3fType v; util::VectorSet(&v, 0.0f, 0.0f, 0.0f); util::VectorSetX(&v, random.GetSigned()); util::VectorSetY(&v, random.GetSigned()); util::VectorSetZ(&v, random.GetSigned()); vectors[i] = v;
        util::VectorSetX(&v, random.GetSigned()); util::VectorSetY(&v, random.GetSigned()); util::VectorSetZ(&v, random.GetSigned()); v.v = Normalize(v.v); normals[i] = v;
    }
}
} } }
