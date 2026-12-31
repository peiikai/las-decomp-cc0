// A state of an actor that turns with something it holds: the rotation of the thing times the actor's own goes into the step. Names are guesses.
#include <vector>
#include "actor/Matrix.h"

struct Placement { Lanes mPosition, mRotation, mScale; };
extern Placement gDefaultPlacement;                                                       // 0x1cc6e10
extern float gFrameTime;                                                                  // 0x1cc6e88
struct Transform {
    void updateWorld();                                                                   // 0x0fb63e0
    const Placement& world() noexcept { if (mDirty) updateWorld(); return mWorld; }
    char _0[0xb0];
    Placement mWorld;                                                                     // 0xb0
    bool mDirty;                                                                          // 0xe0
};

namespace per {
#define V(n) virtual void v##n();
struct Shape {
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(0a) V(0b) V(0c) V(0d) V(0e) V(0f)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    virtual const Placement& placement();                                                 // 0xd0
};
struct Body {
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(0a) V(0b) V(0c) V(0d) V(0e) V(0f)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(1a) V(1b) V(1c) V(1d) V(1e) V(1f) V(20)
    virtual Shape* shape();                                                               // 0x108
};
struct Holder {
    const Placement& placement() const noexcept { return mBody->shape()->placement(); }
    void* _0;
    Body* mBody;
};
struct Hit;
struct Player {
    void beforeStep();                                                                    // 0x0d343e0
    const Placement& world() const { if (!mTransform) return gDefaultPlacement; return mTransform->world(); }
    char _0[0x80];
    Transform* mTransform;                                                                // 0x80
    char _88[0x14e0];
    Holder* mHolder;                                                                      // 0x1568
    char _1570[0x90];
    std::vector<Hit*> mHits, mTouches;                                                    // 0x1600, 0x1618
};
struct Step {
    void go(Player& p, const nn::util::Vector3f& move, float a, float time, const Lanes& rotation) const;                      // 0x0d57260
    void turn(Player& p, float time, const Lanes& rotation) const noexcept { go(p, nn::util::Vector3f::ConstantZero, 0.0f, time, rotation); }
};
struct HoldingState {
    V(00) V(01) V(02) V(03) V(04) V(05) V(06)
    virtual void onHits(std::vector<Hit*>& hits, std::vector<Hit*>& touches);             // 0x38
    void update(Player& p);
};
void HoldingState::update(Player& p) {
    if (p.mHits.size() != 0 || p.mTouches.size() != 0) {
        onHits(p.mHits, p.mTouches);
        p.beforeStep();
    }
    float time = gFrameTime;
    const Placement& held = p.mHolder->placement();
    const Placement& own = p.world();
    Lanes rotation = product(held.mRotation, own.mRotation);
    Step().turn(p, time, rotation);
}
}
// family 0x0dd2790 _ZN3per12HoldingState6updateERNS_6PlayerE
