// level: O3 no-exceptions
// flags: -g
// nn::ui2d::TextureMap: a texture of a material and how it is read.
#include "sdk/base.h"
#include "sdk/ui2d_Material.h"
namespace nn { namespace ui2d {
// 0x116f9b0 _ZN2nn4ui2d10TextureMap3SetEPKv
void TextureMap::Set(const void* newTexture) { texture = nullptr; if (newTexture != nullptr) { texture = newTexture; wrapS = 0; wrapT = 0; minFilter = 1; magFilter = 1; } isOwned = 0; depth = 0; isCaptured = 0; }
// 0x116fa30 _ZN2nn4ui2d10TextureMap7SetWrapEii
void TextureMap::SetWrap(int s, int t) { wrapS = s; wrapT = t; }
// 0x116fa50 _ZN2nn4ui2d10TextureMap9SetFilterEii
void TextureMap::SetFilter(int min, int mag) { minFilter = min; magFilter = mag; }
// 0x116f9f0 _ZN2nn4ui2d10TextureMap9SetTargetEPKv
void TextureMap::SetTarget(const void* target) { if (target != nullptr) { texture = target; wrapS = 0; wrapT = 0; minFilter = 1; magFilter = 1; } }
} }  // namespace nn::ui2d
