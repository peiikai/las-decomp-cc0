// Where an enemy is hit: at one of its shapes, or at its own place when it has no shapes. One pair of functions for each class; the class only
// shows in the address. Also the function that each of these classes keeps in a static member, for those who only want one place. Names are guesses.
#include "nn/Vector3f.h"
#include <functional>
#include <vector>

#define KEEP __attribute__((used))
using nn::util::Vector3f;
extern const Vector3f cOrigin;                              // 0x1cc6e10

struct Placement {
    void update();                                           // 0xfb63e0
    const Vector3f& getPosition() { if (mIsChanged) update(); return mPosition; }
    char _0[0xb0];
    Vector3f mPosition;                                      // 0xb0
    char _c0[0x20];
    bool mIsChanged;                                         // 0xe0
};

struct Float3 { float x, y, z; };
struct Collider {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual const Float3& getCenter(int shape) const;        // 0x38
    virtual void v8();
    virtual const Float3& getOffset(int shape) const;        // 0x48
};
struct HitShape {
    char _0[0x18];
    int mShape;                                              // 0x18
    int mOffset;                                             // 0x1c
    Collider* mCollider;                                     // 0x20
    Vector3f getPosition() const {
        const Float3& a = mCollider->getCenter(mShape);
        const Float3& b = mCollider->getOffset(mOffset);
        return Vector3f(a.x + b.x, a.y + b.y, a.z + b.z);
    }
};

struct Hittable {
    char _0[0x80];
    Placement* mPlacement;                                   // 0x80
    char _88[0x90];
    std::vector<HitShape*> mShapes;                          // 0x118
    Vector3f getOwnPosition() const { if (!mPlacement) return cOrigin; return mPlacement->getPosition(); }
    Vector3f getHitPosition(size_t) const noexcept { return getOwnPosition(); }
};

namespace per {
template <int N> struct Enemy : Hittable {
    Vector3f getHitPosition() const noexcept;
    Vector3f getHitPosition(size_t index) const noexcept;
    static std::function<Vector3f(const Hittable&)> sGetPosition;
};
template <int N> KEEP Vector3f Enemy<N>::getHitPosition() const noexcept {
    if (mShapes.size() == 0) return getOwnPosition();
    return mShapes.front()->getPosition();
}
template <int N> KEEP Vector3f Enemy<N>::getHitPosition(size_t index) const noexcept {
    if (mShapes.size() == 0) return getOwnPosition();
    if (index < mShapes.size()) return mShapes[index]->getPosition();
    return Hittable::getHitPosition(index);
}
// One type for all classes: they share its destructor (0x1586c0), which is not that of std::function<void()> (0x11f40).
template <int N> std::function<Vector3f(const Hittable&)> Enemy<N>::sGetPosition = [](const Hittable& enemy) {      // 0x158760
    return static_cast<const Enemy&>(enemy).getHitPosition(0);
};
template struct Enemy<0>;
}

// Matched against the game (one address of each family):
// family 0x0158660 __cxx_global_var_init
// family 0x01f3ca0 _ZNK3per5EnemyILi0EE14getHitPositionEv
// family 0x0158770 _ZNK3per5EnemyILi0EE14getHitPositionEm
// family 0x0158760 _ZNSt3__110__function6__funcIN3per5EnemyILi0EE12sGetPositionMUlRK8HittableE_ENS_9allocatorIS8_EEFN2nn4util8Vector3fES7_EEclES7_
// family 0x01586c0 _ZNSt3__18functionIFN2nn4util8Vector3fERK8HittableEED2Ev
