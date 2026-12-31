#pragma once
// Areas of the level: something that notices what enters it. An area is a sphere, a capsule or a box; the numbers of the kinds are those of PhysX.
// The constructors are in lib/area.cpp and lib/shape.cpp. Names are guesses; offsets from the game.
#include "lib/phase.h"
#include "engine/Signal.h"

namespace nn { namespace util {
struct alignas(16) Vector3f { long a, b; __attribute__((visibility("default"))) static const Vector3f ConstantOne, ConstantZero; };
struct alignas(16) Quaternion { long a, b; __attribute__((visibility("default"))) static const Quaternion ConstantIdentity; };
}}
typedef float Lanes __attribute__((neon_vector_type(4)));

namespace per {
struct Seen;

struct Transform { nn::util::Vector3f mPosition; nn::util::Quaternion mRotation; nn::util::Vector3f mScale; };
extern const Transform cStanding;                            // 0x1cc6e10

// The group of objects that an area looks for; 11 is the usual one.
struct Layer { Layer(char v) : value(v) {} char value; };

struct Contact { virtual ~Contact(); };
struct AreaBase : Phase, Contact {                           // vtable 0x1c50420
    AreaBase(Where place, const std::weak_ptr<Seen>& owner);   // 0x10b9b20
    ~AreaBase() override;
    char _150[0x270 - 0x150];
};

enum : int { cSphere = 0, cCapsule = 2, cBox = 3 };
struct Extents { float x, y, z; };
struct Geometry { int mType; constexpr Geometry(int type) : mType(type) {} };
struct alignas(8) Sphere : Geometry { enum { cType = cSphere }; constexpr Sphere() : Geometry(cSphere), mRadius(0) {} float mRadius; };
struct alignas(8) Capsule : Geometry { enum { cType = cCapsule }; Capsule() : Geometry(cCapsule), mRadius(0), mHalfHeight(0) {} float mRadius, mHalfHeight; };
struct alignas(8) Box : Geometry { enum { cType = cBox }; Box() : Geometry(cBox), mHalf{0, 0, 0} {} Extents half() const { return mHalf; } Extents mHalf; };

struct Shape {
    Shape(char type) : mType(type) {}
    virtual ~Shape();
    char mType;
    Geometry* mGeometry;
};
template <class G> struct ShapeOf : Shape {
    ShapeOf(const G& own = G(), bool on = true, const Layer& layer = Layer(11));
    ~ShapeOf() override;
    G mOwn;
    bool mOn;
    char mLayer;
};
template <class G> struct Area final : AreaBase {
    Area(Where place, const std::weak_ptr<Seen>& owner, const Shape& like, bool on, const Layer& layer);
    Area(Where place, const std::weak_ptr<Seen>& owner, const Shape& like, const Transform& transform, bool on, const Layer& layer);
    Area(Where place, const std::weak_ptr<Seen>& owner, const Lanes& half, bool on, const Layer& layer);
    Area(Where place, const std::weak_ptr<Seen>& owner, float radius, bool on, const Layer& layer);
    Area(Where place, const std::weak_ptr<Seen>& owner, float radius, float height, bool on, const Layer& layer);
    ~Area() override;
    void finish(bool on, const Layer& layer) { mShape.mOn = on; mShape.mLayer = layer.value; }
    ShapeOf<G> mShape;                                       // 0x270
    Transform mOwnPlace, mShapePlace;                        // 0x2a0, 0x2d0
    float mA, mB, mC;                                        // 0x300
    int mRest[5];
};
}
