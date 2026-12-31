// nn::ui2d::detail::TexCoordArray: the texture coordinates of a pane, four corners a set. Names after nw::lyt.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace ui2d { namespace detail {
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
// 0x11518f0 _ZN2nn4ui2d6detail13TexCoordArray4FreeEv
void TexCoordArray::Free() { if (data != nullptr) { Layout::FreeMemory(data); data = nullptr; capacity = 0; size = 0; } }
// 0x1151920 _ZN2nn4ui2d6detail13TexCoordArray7ReserveEi
void TexCoordArray::Reserve(int count) {
    if (capacity < count) { if (data != nullptr) { Layout::FreeMemory(data); data = nullptr; capacity = 0; size = 0; } TexCoordQuad* p = static_cast<TexCoordQuad*>(Layout::AllocateMemory(sizeof(TexCoordQuad) * static_cast<u32>(count))); *reinterpret_cast<u64*>(p) = 0; data = p; if (p != nullptr) { capacity = static_cast<u8>(count); } }
}
static inline util::Float2 MakeFloat2(float x, float y) { util::Float2 v; v.x = x; v.y = y; return v; }
// 0x1151980 _ZN2nn4ui2d6detail13TexCoordArray7SetSizeEi
void TexCoordArray::SetSize(int count) {
    if (data != nullptr && capacity >= count) {
        static const TexCoordQuad quad = { { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f } } }; for (int i = size; i < count; ++i) { for (int j = 0; j < 4; ++j) { data[i].v[j] = quad.v[j]; } }
        size = static_cast<u8>(count);
    }
}
// 0x1151a40 _ZN2nn4ui2d6detail13TexCoordArray8SetCoordEiRKNS1_12TexCoordQuadE
void TexCoordArray::SetCoord(int index, const TexCoordQuad& quad) { data[index].v[0] = quad.v[0]; data[index].v[1] = quad.v[1]; data[index].v[2] = quad.v[2]; data[index].v[3] = quad.v[3]; }
// 0x1151a90 _ZN2nn4ui2d6detail13TexCoordArray4CopyEPKvi
void TexCoordArray::Copy(const void* source, int count) {
    const TexCoordQuad* from = static_cast<const TexCoordQuad*>(source); size = Max(size, static_cast<u8>(count));
    for (int i = 0; i < count; ++i, ++from) { for (int j = 0; j < 4; ++j) { data[i].v[j] = MakeFloat2(from[0].v[j].x, from[0].v[j].y); } }
}
} } }  // namespace nn::ui2d::detail
