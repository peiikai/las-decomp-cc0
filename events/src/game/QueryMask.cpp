// Which layers a search in the physics world looks at. Names are guesses.
#include <array>
#include "game/Collision.h"

namespace {
struct QueryMask {
    QueryMask(unsigned mask) : mMask(mask) {}
    unsigned mMask;
};
}  // namespace

// 0x0829c60 _Z9queryMaskj
unsigned queryMask(unsigned kind) {
    static const std::array<QueryMask, 21> cMasks = {{
        0xd7077dc1, 0xd7077dc1, 0xd1f73dc6, 0xd1f73fc8, 0xd1773cc7, 0x00000803, 0xd7073fc4, 0xd7073fc5, 0x810338d1, 0x85026092, 0x800678cb,
        0x00043801, 0x81024081, 0x00040001, 0x81021081, 0x00002001, 0x00002803, 0xd5077dc1, 0x00020001, 0x00004001, 0xc7024081,
    }};
    return cMasks.at(kind).mMask;
}

// 0x0829df0 _Z12setQueryMaskRK8ShapeRefj
void setQueryMask(const ShapeRef& shape, unsigned kind) {
    if (shape.mShape == nullptr) return;
    unsigned mask = queryMask(kind);
    shape.mShape->setQueryFilter(QueryWords(mask));
}
