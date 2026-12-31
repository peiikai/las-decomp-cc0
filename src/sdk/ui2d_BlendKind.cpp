// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the blend states that every layout shares. Names are guesses.
#include "sdk/ui2d_Material.h"
namespace nn { namespace ui2d {
struct BlendModeValue : ResBlendMode { BlendModeValue(int o, int s, int d, int l) { operation = o; source = s; destination = d; logicOperation = l; } };
// 0x1152cf0 _ZN2nn4ui2d19GetSharedBlendModesEPPKNS0_12ResBlendModeES4_
void GetSharedBlendModes(const ResBlendMode** colors, const ResBlendMode** alphas) {
    static const BlendModeValue s_Colors[6] = { BlendModeValue(1, 4, 5, 0), BlendModeValue(0, 0, 0, 0), BlendModeValue(1, 4, 1, 0), BlendModeValue(3, 4, 1, 0), BlendModeValue(1, 0, 8, 0), BlendModeValue(1, 4, 5, 0) };
    static const BlendModeValue s_Alphas[6] = { BlendModeValue(1, 4, 5, 0), BlendModeValue(0, 0, 0, 0), BlendModeValue(1, 4, 1, 0), BlendModeValue(3, 4, 1, 0), BlendModeValue(1, 0, 8, 0), BlendModeValue(5, 1, 1, 0) };
    *colors = s_Colors; *alphas = s_Alphas;
}
inline bool IsEqual(const ResBlendMode& a, const ResBlendMode& b) { return a.operation == b.operation && a.source == b.source && a.destination == b.destination && a.logicOperation == b.logicOperation; }
// 0x11532d0 _ZN2nn4ui2d12GetBlendKindEPKNS0_12ResBlendModeES3_
int GetBlendKind(const ResBlendMode* color, const ResBlendMode* alpha) {
    const ResBlendMode *colors, *alphas; GetSharedBlendModes(&colors, &alphas);
    for (int i = 0; i < 6; ++i) { if (IsEqual(colors[i], *color) && IsEqual(alphas[i], *alpha)) { return i; } }
    return 7;
}
} }  // namespace nn::ui2d
