// The layers of a body. Names are guesses.
#include "game/Collision.h"

// 0x07cb4b0 _Z11touchedMaskNSt3__110shared_ptrI4BodyEE
LayerMask touchedMask(std::shared_ptr<Body> body) noexcept {
    return body && body->countShapes() ? body->getShape(0)->mask() : 0;
}

// 0x07d4500 _Z8layerBitNSt3__110shared_ptrI13CharacterBodyEE
unsigned layerBit(std::shared_ptr<CharacterBody> body) noexcept {
    if (!body || !body->countShapes()) return 0;
    return 1u << body->getShape(0)->layer();
}

// 0x0757e40 _Z9addLayersNSt3__110shared_ptrI13CharacterBodyEEj
void addLayers(std::shared_ptr<CharacterBody> body, unsigned layers) noexcept {
    if (!body || !body->countShapes()) return;
    {
        CollisionFilter filter = body->filter(0);
        filter.addMask(layers);
        body->setFilter(0, filter);
    }
    for (unsigned i = 1; i < body->countShapes(); ++i) {
        CollisionFilter filter = body->filter(i);
        filter.addMask(layers);
        body->setFilter(i, filter);
    }
}

// 0x07cbcf0 _Z9addToMaskNSt3__110shared_ptrI4BodyEE9LayerMask
void addToMask(std::shared_ptr<Body> body, LayerMask mask) noexcept {
    if (!body) return;
    for (unsigned i = 0; i < body->countShapes(); ++i) {
        CollisionFilter filter = body->filter(i);
        filter.addMask(mask.mMask);
        body->setFilter(i, filter);
    }
}

// The number of the lowest bit that is set.
static inline unsigned lowestBit(unsigned bits) {
    unsigned count = (bits & -bits) - 1;
    count = (count & 0x55555555) + (count >> 1 & 0x55555555);
    count = (count & 0x33333333) + (count >> 2 & 0x33333333);
    count = (count & 0x07070707) + (count >> 4 & 0x07070707);
    count = (count & 0x000f000f) + (count >> 8 & 0x000f000f);
    return (count + (count >> 16)) & 0x3f;
}

// 0x07d4f90 _Z8setLayerNSt3__110shared_ptrI4BodyEEj
void setLayer(std::shared_ptr<Body> body, unsigned bit) noexcept {
    if (!body) return;
    for (unsigned i = 0; i < body->countShapes(); ++i) {
        CollisionFilter filter = body->filter(i);
        filter.setLayer(lowestBit(bit));
        body->setFilter(i, filter);
    }
}

// 0x07d0d90 _Z16setDefeatedLayerNSt3__110shared_ptrI4BodyEE
void setDefeatedLayer(std::shared_ptr<Body> body) noexcept {
    if (!body) return;
    for (unsigned i = 0; i < body->countShapes(); ++i) {
        CollisionFilter filter = body->filter(i);
        filter.setLayer(1);
        body->setFilter(i, filter);
    }
}
