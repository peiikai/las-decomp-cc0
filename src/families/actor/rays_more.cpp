// More lines sent through the physics of the level, see actor/RayCast.h and rays.cpp. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp ray_physics.cpp
#include "actor/RayCast.h"
#include "actor/Birth.h"
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace nn { namespace util { namespace detail {
struct SinCosSample { float cos, sin, cosStep, sinStep; };
extern const __attribute__((visibility("default"))) SinCosSample SinCosSampleTable[256];
}}}
namespace ray {
using birth::Body;
struct Angle { unsigned mValue; };                                  // a whole turn is 2^32
inline Vector3f operator*(const Vector3f& a, float b) { Vector3f r; r.mValue = a.mValue * b; return r; }
inline void sinCosOf(float* sin, float* cos, unsigned angle) {
    const nn::util::detail::SinCosSample* sample = &nn::util::detail::SinCosSampleTable[angle >> 24];
    const float rest = float(angle & 0xffffff) * (1.0f / 0x1000000);
    *sin = sample->sin + sample->sinStep * rest;
    *cos = sample->cos + sample->cosStep * rest;
}
inline Vector3f directionOf(const Angle& way) { float sin, cos; sinCosOf(&sin, &cos, way.mValue); return Vector3f(sin, 0, cos); }
struct AheadLooker : Object {
    USED bool isBlocked(const Angle& way) const;
    const Vector3f& position() const { if (!mBody) return Body::sNowhere.mAt; return mBody->position(); }
    char _44[0x80 - 0x44];
    Body* mBody;                                                    // 0x080
};
// family 0x043b640 _ZNK3ray11AheadLooker9isBlockedERKNS_5AngleE
bool AheadLooker::isBlocked(const Angle& way) const {
    Physics* const& engine = physics();
    Vector3f from = position();
    const Vector3f ahead = directionOf(way);
    const Vector3f to = from + ahead * 1.6f;
    Ray ray;
    return engine->castLine(ray, from, to, layersOnly(0x810300c8));
}

struct Mover { V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28)
    V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) virtual unsigned layers(); }; // 0x128
struct Seer : Object {
    USED bool strikes(const Vector3f& from, const Vector3f& to, Vector3f& at) const;
    char _44[0xa8 - 0x44];
    unsigned mId;                                                   // 0x0a8
    char _ac[0x2b0 - 0xac];
    Mover* mMover;                                                  // 0x2b0
};
// family 0x099d4c0 _ZNK3ray4Seer7strikesERKN2nn4util8Vector3fES5_RS3_
bool Seer::strikes(const Vector3f& from, const Vector3f& to, Vector3f& at) const {
    Physics* const& engine = physics();
    Ray ray;
    if (engine) {
        const unsigned layers = mMover->layers();
        if (engine->castLine(ray, from, to, Filter(layers, mId))) {
            at = ray.position();
            return true;
        }
    }
    return false;
}
}
