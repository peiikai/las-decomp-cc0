// The ground under a place: a line sent down through the physics of the level, see actor/RayCast.h. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp ray_physics.cpp
#include "actor/RayCast.h"
#include "actor/Birth.h"
#define USED __attribute__((used))
namespace ray {
using birth::Body;
inline Vector3f operator-(const Vector3f& a) { Vector3f r; r.mValue = Lanes{0, 0, 0, 0} - a.mValue; return r; }
struct Footing : Surface { USED void readUnder(Body& body, unsigned id); };
// family 0x01222e0 _ZN3ray7Footing9readUnderERN5birth4BodyEj
void Footing::readUnder(Body& body, unsigned id) {
    Physics* const& engine = physics();
    Vector3f from = body.position();
    const Vector3f down = -Vector3f::ConstantUnitY;
    Ray ray;
    engine->cast(ray, from, down, Filter(0x814004c2, id), 0.15f);
    if (!ray.isHit()) clear();
    else take(*ray.mTouch, ray.object(), ray.face());
}

struct Known { char _0[0x10]; Vector3f mAt; Surface mSurface; bool mIsKnown; };      // 0x10, 0x20, 0x24: the last answer
inline bool isClose(float a, float b) { return __builtin_fabsf(b - a) < 0.0001f; }
inline bool isNear(const Vector3f& a, const Vector3f& b) {
    return isClose(b.GetX(), a.GetX()) && isClose(b.GetY(), a.GetY()) && isClose(b.GetZ(), a.GetZ());
}
struct Ground : Surface { USED void find(Known& known, const Vector3f& from, const Vector3f& direction, const Filter& filter, float length); };
// family 0x00307a0 _ZN3ray6Ground4findERNS_5KnownERKN2nn4util8Vector3fES7_RKNS_6FilterEf
void Ground::find(Known& known, const Vector3f& from, const Vector3f& direction, const Filter& filter, float length) {
    if (known.mIsKnown && isNear(from, known.mAt)) { mBits = known.mSurface.mBits; return; }
    Physics* const& engine = physics();
    Ray ray;
    engine->cast(ray, from, direction, filter, length);
    unsigned bits = 0;
    if (ray.isHit()) {
        Surface surface;
        surface.take(*ray.mTouch, ray.object(), ray.face());
        bits = surface.mBits;
    }
    known.mAt = from;
    known.mSurface.mBits = bits;
    known.mIsKnown = true;
    mBits = bits;
}

USED unsigned short kindUnder(const Vector3f& at);
// family 0x03fd070 _ZN3ray9kindUnderERKN2nn4util8Vector3fE
unsigned short kindUnder(const Vector3f& at) {
    Physics* const& engine = physics();
    if (!engine) return 0;
    const Vector3f from = at + Vector3f(0, 0.5f, 0), to = at + Vector3f(0, -0.5f, 0);
    Ray ray;
    engine->castLine(ray, from, to, layersOnly(0x48));
    if (!ray.isHit()) return 0;
    Surface surface;
    surface.take(*ray.mTouch, ray.object(), ray.face());
    return surface.kind();
}
USED bool isSpecialUnder(const Vector3f& at);
// family 0x0426a10 _ZN3ray14isSpecialUnderERKN2nn4util8Vector3fE
bool isSpecialUnder(const Vector3f& at) {
    Physics* const& engine = physics();
    if (!engine) return false;
    const Vector3f from = at + Vector3f(0, 0.5f, 0), to = at + Vector3f(0, -0.5f, 0);
    Ray ray;
    engine->castLine(ray, from, to, layersOnly(0x48));
    if (!ray.isHit()) return false;
    Surface surface;
    surface.take(*ray.mTouch, ray.object(), ray.face());
    const unsigned short kind = surface.kind();
    return kind >= 21 && kind <= 24;
}

int footingOf(Owner* owner, const std::shared_ptr<Struck>& object, unsigned face, const Vector3f& normal, bool isExact) noexcept;     // 0x0bbc0b0
USED bool findFooting(unsigned id, Vector3f& out, Physics* const& engine, const Vector3f& from, Vector3f to, bool isExact);
// family 0x0bbbc80 _ZN3ray11findFootingEjRN2nn4util8Vector3fERKPNS_7PhysicsERKS2_S2_b
bool findFooting(unsigned id, Vector3f& out, Physics* const& engine, const Vector3f& from, Vector3f to, bool isExact) {
    Ray ray;
    if (!engine->castLine(ray, from, to, layersFor(0x810200d3, id))) return false;
    Owner* owner = ray.owner();
    if (footingOf(owner, ray.object(), ray.face(), ray.normal(), isExact) != 2) return false;
    out = ray.position();
    return true;
}
}
