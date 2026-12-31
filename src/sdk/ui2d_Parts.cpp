// level: O3 no-exceptions
// flags: -g
// nn::ui2d::Parts: a part of a layout, itself a layout.
#include "sdk/base.h"
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
template <int Size> inline bool IsEqualName(const char* a, const char* b) { for (int i = 0; i < Size; ++i) { if (a[i] != b[i]) { return false; } if (a[i] == 0) { return true; } } return true; }
// 0x116c920 _ZN2nn4ui2d5PartsC2EPKNS0_7ResPaneES4_RKNS0_11BuildArgSetE
Parts::Parts(const ResPane* block, const ResPane*, const BuildArgSet& args) : Pane(nullptr, nullptr, block, args), layout(nullptr) {}
// 0x116ca20 _ZN2nn4ui2d5Parts23FindPaneByNameRecursiveEPKc
Pane* Parts::FindPaneByNameRecursive(const char* text) { return IsEqualName<24>(name, text) ? this : nullptr; }
// 0x116ca70 _ZN2nn4ui2d5Parts27FindMaterialByNameRecursiveEPKc
Material* Parts::FindMaterialByNameRecursive(const char* text) {
    const u8 count = GetMaterialCount(); for (int i = 0; i < count; ++i) { if (Material* material = GetMaterial(i)) { if (IsEqualName<28>(material->name, text)) { return material; } } } return nullptr;
}
// 0x116c970 _ZN2nn4ui2d5PartsC2ERKS1_
Parts::Parts(const Parts& other) : Pane(other), layout(nullptr) {}
} }  // namespace nn::ui2d
