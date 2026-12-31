// Where an enemy comes in: a point of a rail has two sides, the enemy takes the second one when the player stands close to the first.
// Every class has its own copy. Names are guesses.
// build: lto
#include <vector>
#include "actor/Mover.h"
#include "lib/states.h"
#include "actor/PlayerManager.h"

struct Float3 { float x, y, z; };
struct RailPoint {
    Float3 mPosition;                            // 0x00
    char _c[0x20];
    unsigned short mSideCount;                   // 0x2c
    char _2e[2];
    unsigned short mSides[2];                    // 0x30: which offsets
};
struct Rail {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual const RailPoint& point(int index) const;     // 0x38
    virtual void v8();
    virtual const Float3& offset(int index) const;       // 0x48
};
struct RailNode {
    char _0[0x18];
    int mPoint;                                  // 0x18
    Rail* mRail;                                 // 0x20
    const RailPoint& point() const { return mRail->point(mPoint); }
    Vector3f side(const RailPoint& from, int which) const {
        const int side = point().mSides[which];
        const Float3& offset = mRail->offset(side);
        return Vector3f(from.mPosition.x + offset.x, from.mPosition.y + offset.y, from.mPosition.z + offset.z);
    }
};

inline const Vector3f& positionOf(const Object& o) {                                 // as in enemy_move.cpp
    const Component* body = *reinterpret_cast<const Component* const*>(reinterpret_cast<const char*>(&o) + 0x80);
    if (body) return body->position();
    return cOrigin;
}
inline Vector3f operator-(const Vector3f& a, const Vector3f& b) { Vector3f r; r.mValue = a.mValue - b.mValue; return r; }

inline bool isThere(std::shared_ptr<PlayerActor> p) { return p && !(p->mFlags & Object::cDead); }        // as isAlive of lib/states.h

// Seen from above: the height does not count.
inline float distanceSquaredXZ(const Vector3f& a, const Vector3f& b) {
    typedef signed char Bytes __attribute__((neon_vector_type(8)));
    const Vector3f way = a - b;
    const Vector3f::Lanes square = way.mValue * way.mValue;
    const Vector3f::HalfLanes xz = __builtin_shufflevector(square, square, 0, 2);
    return Vector3f::HalfLanes(__builtin_neon_vpadd_v(Bytes(xz), Bytes(xz), 9))[0];
}

// The second side of the point if the player stands within 1.6 units of the first.
inline Vector3f awayFromPlayer(const RailNode& node, const RailPoint& point, const Vector3f& position, const std::shared_ptr<PlayerActor>& player) {
    if (!isThere(player)) return position;
    if (distanceSquaredXZ(positionOf(*player), position) > 1.6f * 1.6f) return position;
    return node.side(point, 1);
}

namespace per {
struct Enemy : Object {
    __attribute__((used)) Vector3f startPosition(size_t index) const;
    char _44[0xd4];
    std::vector<RailNode*> mRailNodes;           // 0x118
};

// family 0x016b060 _ZNK3per5Enemy13startPositionEm
// Has no profile counts of its own; those of awayFromPlayer show in the place of the clean-up blocks (rare to common).
Vector3f Enemy::startPosition(size_t index) const {
    if (mRailNodes.size() == 0) return positionOf(*this);
    if (index >= mRailNodes.size()) return positionOf(*this);
    const RailNode& node = *mRailNodes[index];
    const RailPoint& point = node.point();
    if (point.mSideCount != 2) return positionOf(*this);
    Vector3f position = node.side(point, 0);
    std::shared_ptr<PlayerActor> player = PlayerManager::instance().player();
    return awayFromPlayer(node, point, position, player);
}
}
