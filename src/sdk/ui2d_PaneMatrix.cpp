// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the matrix of a pane as its parent sees it, and the colors of the combiner. Names are guesses.
#include "sdk/ui2d_Material.h"
#include "sdk/ui2d_RowMatrix.h"
namespace nn { namespace ui2d {
// OPEN 0x117c180 _ZN2nn4ui2d14GetLocalMatrixEPKNS0_4PaneE: the inverse of a matrix, only order and registers; a search over the order of the nine elements reached 88 lines
RowMatrix GetLocalMatrix(const Pane* pane) {
    const RowMatrix& own = reinterpret_cast<const RowMatrix&>(pane->globalMatrix); if (pane->parent == nullptr) { return own; }
    RowMatrix inverse, result; InvertMatrix(&inverse, reinterpret_cast<const RowMatrix&>(pane->parent->globalMatrix)); MultiplyMatrix(&result, inverse, own); return result;
}
// 0x114f790 _ZN2nn4ui2d16GetCombinerColorEPKNS0_8MaterialEj
util::Unorm8x4 GetCombinerColor(const Material* material, u32 index) {
    const bool d = material->GetBits().detailed, c = material->GetBits().combiner;
    if (static_cast<int>(index) <= 4 && d) { return reinterpret_cast<const util::Unorm8x4&>(MaterialPieces::Get<DetailedCombinerParameter, MaterialPieces::Detailed>(material)->colors[index % 5]); }
    if (static_cast<int>(index) <= 4 && c) { return reinterpret_cast<const util::Unorm8x4&>((MaterialPieces::Get<CombinerUserParameter, MaterialPieces::Combiner>(material)->v + 24)[index % 5]); }
    const util::Unorm8x4 white = { { 255, 255, 255, 255 } }; return white;
}
struct UserColors { float v[24]; util::Unorm8x4 colors[5]; }; struct DetailedColors { u32 p0; util::Unorm8x4 colors[5]; };
inline util::Unorm8x4 GetC(const UserColors* p, u8 index) { return p->colors[index % 5]; }
inline util::Unorm8x4 GetD(const DetailedColors* p, u8 index) { return p->colors[index % 5]; }
inline int GetElement(const util::Unorm8x4 c, int index) { switch (index) { case 0: return c.v[0]; case 1: return c.v[1]; case 2: return c.v[2]; case 3: return c.v[3]; default: return 0; } }
struct MaterialColors { u64 p0; util::Unorm8x4 colors[2]; };
// 0x114f4f0 _ZN2nn4ui2d15GetColorElementEPKNS0_8MaterialEi
int GetColorElement(const Material* material, int index) {
    if (index < 28) {
        const u32 slot = index / 4;
        if (slot < 2) { const MaterialColors* m = reinterpret_cast<const MaterialColors*>(material); switch (index % 4) { case 0: return m->colors[slot].v[0]; case 1: return m->colors[slot].v[1]; case 2: return m->colors[slot].v[2]; case 3: return m->colors[slot].v[3]; default: return 0; } }
        if (slot < 7) {
            if (material->GetBits().detailed) { const util::Unorm8x4 color = GetCombinerColor(material, slot - 2); return GetElement(color, index % 4); }
            if (material->GetBits().combiner) { const UserColors* p = MaterialPieces::Get<UserColors, MaterialPieces::Combiner>(material); const util::Unorm8x4 color = GetC(p, slot - 2); return GetElement(color, index % 4); }
        }
    }
    return 255;
}
inline void PutElement(util::Unorm8x4* c, int index, u8 value) { switch (index) { case 0: c->v[0] = value; break; case 1: c->v[1] = value; break; case 2: c->v[2] = value; break; case 3: c->v[3] = value; break; default: break; } }
inline void SetC(UserColors* p, u32 index, util::Unorm8x4 color) { p->colors[index] = color; }
inline void SetD(DetailedColors* p, u32 index, util::Unorm8x4 color) { p->colors[index] = color; }
inline util::Unorm8x4 WithElement(util::Unorm8x4 color, int index, u8 value) { PutElement(&color, index, value); return color; }
// 0x114f8e0 _ZN2nn4ui2d8Material15SetColorElementEii
void Material::SetColorElement(int index, int value) {
    Material* material = this;
    if (index < 28) {
        const u32 slot = index / 4;
        if (slot < 2) { MaterialColors* m = reinterpret_cast<MaterialColors*>(material); switch (index % 4) { case 0: m->colors[slot].v[0] = value; break; case 1: m->colors[slot].v[1] = value; break; case 2: m->colors[slot].v[2] = value; break; case 3: m->colors[slot].v[3] = value; break; default: break; } }
        else if (slot < 7) {
            if (material->GetBits().detailed) { DetailedColors* p = MaterialPieces::Get<DetailedColors, MaterialPieces::Detailed>(material); const int at = slot - 2; util::Unorm8x4 color = GetD(p, at); switch (index % 4) { case 0: color.v[0] = value; break; case 1: color.v[1] = value; break; case 2: color.v[2] = value; break; case 3: color.v[3] = value; break; default: break; } SetD(p, at, color); }
            else if (material->GetBits().combiner) { UserColors* p = MaterialPieces::Get<UserColors, MaterialPieces::Combiner>(material); const int at = slot - 2; util::Unorm8x4 color = GetC(p, at); PutElement(&color, index % 4, value); SetC(p, at, color); }
        }
    }
}
} }  // namespace nn::ui2d
