// build: lto
// Copies a part of a texture to a part of another one. No address of its own: the game has it inside its callers.
#include "engine/ScreenQuad.h"

namespace engine {

static inline void setRegion(nn::gfx::CopyRegion& region, const Rectangle& r) {
    region.u = r.x;
    region.v = r.y;
    region.width = r.width;
    region.height = r.height;
    region.subresource.setDefault();
    region.subresource.mipLevel = 0;
    region.subresource.arrayIndex = 0;
}
void blit(nn::gfx::CommandBuffer* commands, nn::gfx::Texture* to, Rectangle toPart, nn::gfx::Texture* from, Rectangle fromPart, int filter) {
    nn::gfx::CopyRegion toRegion;
    setRegion(toRegion, toPart);
    nn::gfx::CopyRegion fromRegion;
    setRegion(fromRegion, fromPart);
    nn::gfx::blitTexture(commands, to, toRegion, from, fromRegion, filter);
}

}  // namespace engine
