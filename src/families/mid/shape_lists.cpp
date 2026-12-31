// build: lto
// flags: -g
// The lists of collision shapes with which an actor hurts others (AttackParams) or is hurt (ColliderParams); see lib/damage.h.
// Here the entries are spelled out. Names are guesses; the geometries are laid out like those of PhysX.
#include "actor/std.h"
#include <new>
#include <vector>
#include "nn/Vector3f.h"

#define KEEP __attribute__((used))

namespace nn { namespace util {
struct __attribute__((visibility("default"))) Quaternion { typedef float Lanes __attribute__((neon_vector_type(4))); Lanes mValue; static const Quaternion ConstantIdentity; };
}}

namespace per {
using nn::util::Vector3f; using nn::util::Quaternion;

struct Vec3 { float x, y, z; };
struct Scale {
    Scale() : x(1), y(1), z(1), qx(0), qy(0), qz(0), qw(1) {}
    Scale& operator=(const Scale& o) { x = o.x; y = o.y; z = o.z; qx = o.qx; qy = o.qy; qz = o.qz; qw = o.qw; return *this; }
    float x, y, z, qx, qy, qz, qw;
};
struct Padding { Padding() { for (int i = 0; i < 3; i++) _0[i] = 0; } char _0[3]; };

struct Shape {
    enum Kind : unsigned char { cSphere, cPlane, cCapsule, cBox, cConvex, cMesh };
    Shape(Kind kind) : mKind(kind) {}
    virtual ~Shape();
    Kind mKind;                                  // 0x08
    void* mData;                                 // 0x10
};
struct SphereShape : Shape {                     // vtable 0x1c50b98
    union Data { Data() : all(0) {} long all; struct { int kind; float radius; }; } mSphere;
    SphereShape() : Shape(cSphere) { mData = &mSphere; }
    void setRadius(float radius) { mSphere.radius = radius; }
    explicit SphereShape(float radius) : SphereShape() { mSphere.radius = radius; }
    SphereShape(const Shape& o) : SphereShape() { mSphere.radius = static_cast<const Data*>(o.mData)->radius; }
    ~SphereShape();
};
struct PlaneShape : Shape {                      // vtable 0x1c50b70
    struct alignas(8) Data { Data() : kind(cPlane) {} int kind; } mPlane;
    PlaneShape() : Shape(cPlane) { mData = &mPlane; }
    PlaneShape(const Shape& o) : PlaneShape() {}
    ~PlaneShape();
};
struct CapsuleShape : Shape {                    // vtable 0x1c50b20
    struct alignas(8) Data { Data() : kind(cCapsule), radius(0), half(0) {} Data(float r, float h) : kind(cCapsule), radius(r), half(h) {} int kind; float radius, half; } mCapsule;
    CapsuleShape() : Shape(cCapsule) { mData = &mCapsule; }
    CapsuleShape(float radius, float half) : Shape(cCapsule), mCapsule(radius, half) { mData = &mCapsule; }
    CapsuleShape(const Shape& o) : CapsuleShape() {
        mCapsule.radius = static_cast<const Data*>(o.mData)->radius;
        mCapsule.half = static_cast<const Data*>(o.mData)->half;
    }
    ~CapsuleShape();
};
struct BoxShape : Shape {                        // vtable 0x1c50af8
    struct alignas(8) Data { Data() : kind(cBox), half{0, 0, 0} {} Data(float x, float y, float z) : kind(cBox), half{x, y, z} {} int kind; Vec3 half; } mBox;
    BoxShape() : Shape(cBox) { mData = &mBox; }
    BoxShape(float x, float y, float z) : Shape(cBox), mBox(x, y, z) { mData = &mBox; }
    BoxShape(const Shape& o) : BoxShape() { setHalf(static_cast<const Data*>(o.mData)->half); }
    void setHalf(Vec3 half) { mBox.half = half; }
    ~BoxShape();
};
struct ConvexShape : Shape {                     // vtable 0x1c50b48
    struct Data { int kind = cConvex; Scale scale; void* mesh = nullptr; unsigned char flags = 0; Padding _29; };
    Data mConvex;
    ConvexShape(const Shape& o) noexcept;
    ~ConvexShape();
};
struct MeshShape : Shape {                       // vtable 0x1c50bc0
    struct Data { int kind = cMesh; Scale scale; unsigned char flags = 0; Padding _21; void* mesh = nullptr; };
    Data mMesh;
    MeshShape(const Shape& o) noexcept;
    ~MeshShape();
};
KEEP ConvexShape::ConvexShape(const Shape& o) noexcept : Shape(cConvex), mConvex() {
    mData = &mConvex;
    auto* d = static_cast<const Data*>(o.mData);
    mConvex.mesh = d->mesh; mConvex.scale = d->scale; mConvex.flags = d->flags;
}
KEEP MeshShape::MeshShape(const Shape& o) noexcept : Shape(cMesh), mMesh() {
    mData = &mMesh;
    auto* d = static_cast<const Data*>(o.mData);
    mMesh.flags = d->flags; mMesh.scale = d->scale; mMesh.mesh = d->mesh;
}

// Measures of a shape, which side of it lies at the origin, and an offset.
enum Side : unsigned short { cMiddle, cHigh, cLow };                             // for y: the top or the bottom is at the origin
inline void setX(Vector3f& v, float f) { v.mValue[0] = f; }
inline void setY(Vector3f& v, float f) { v.mValue[1] = f; }
inline void setZ(Vector3f& v, float f) { v.mValue[2] = f; v.mValue[3] = 0.0f; }
struct Sides {
    Side y = cMiddle, x = cMiddle, z = cMiddle;
    void place(Vector3f& v, float hx, float hy, float hz) const {
        float f = 0;
        if (x == cLow) f = -hx; else if (x == cHigh) f = hx;
        setX(v, f);
        switch (y) { default: setY(v, 0.0f); break; case cHigh: setY(v, -hy); break; case cLow: setY(v, hy); break; }
        if (z == cMiddle) setZ(v, 0.0f); else if (z == cHigh) setZ(v, -hz); else if (z == cLow) setZ(v, hz); else setZ(v, 0.0f);
    }
};
struct SphereMeasures {
    float radius; Sides sides; Vec3 offset;
    std::shared_ptr<SphereShape> make() const { return std::make_shared<SphereShape>(radius); }
    void place(Vector3f& v) const { sides.place(v, radius, radius, radius); }
};
struct CapsuleMeasures {
    float radius, height; Sides sides; Vec3 offset;
    std::shared_ptr<CapsuleShape> make() const { return std::make_shared<CapsuleShape>(radius, height * 0.5f); }
    void place(Vector3f& v) const { sides.place(v, radius, height * 0.5f + radius, radius); }
};
struct BoxMeasures {
    float x = 1.45f, y = 1.45f, z = 1.45f; Sides sides; Vec3 offset{0, 0, 0};
    std::shared_ptr<BoxShape> make() const { return std::make_shared<BoxShape>(x * 0.5f, y * 0.5f, z * 0.5f); }
    void place(Vector3f& v) const { sides.place(v, x * 0.5f, y * 0.5f, z * 0.5f); }
};

// Room for a shape of any kind.
struct AnyShape {
    __attribute__((noinline)) AnyShape(const Shape& o) noexcept {
        switch (o.mKind) {
        case Shape::cSphere: new (mRoom) SphereShape(o); break;
        case Shape::cPlane: new (mRoom) PlaneShape(o); break;
        case Shape::cCapsule: new (mRoom) CapsuleShape(o); break;
        case Shape::cBox: new (mRoom) BoxShape(o); break;
        case Shape::cConvex: new (mRoom) ConvexShape(o); break;
        case Shape::cMesh: new (mRoom) MeshShape(o); break;
        }
    }
    AnyShape(const AnyShape& o) noexcept : AnyShape(reinterpret_cast<const Shape&>(o)) {}
    alignas(16) char mRoom[0x50];
};

struct Place { Vector3f mPosition; Quaternion mRotation; };
extern const Place cIdentity;                    // 0x1cc6e10

template <int N> struct ShapeEntry {                                    // the two lists do not share their code, so the types differ
    ShapeEntry(const Shape& shape, const char* bone, const Place& place, int layer, int group)
        : mShape(shape), mScale(Vector3f::ConstantOne), mLayer(layer), mGroup(group) { mBone = bone; mPlace.mPosition = place.mPosition; mPlace.mRotation = place.mRotation; }
    ShapeEntry(const Shape& shape, const Place& place, int layer, int group)
        : mShape(shape), mBone(nullptr), mScale(Vector3f::ConstantOne), mLayer(layer), mGroup(group) { mPlace.mPosition = place.mPosition; mPlace.mRotation = place.mRotation; }
    ShapeEntry(const Shape& shape, int layer, int group)
        : mShape(shape), mBone(nullptr), mScale(Vector3f::ConstantOne), mLayer(layer), mGroup(group) { mPlace.mPosition = cIdentity.mPosition; mPlace.mRotation = cIdentity.mRotation; }
    ShapeEntry(const Shape& shape, const char* bone, const Vector3f& side, const Place& place, int layer, int group)
        : mShape(shape), mScale(Vector3f::ConstantOne), mBone(bone), mLayer(layer), mGroup(group) { mPlace.mPosition.mValue = side.mValue + place.mPosition.mValue; mPlace.mRotation.mValue = place.mRotation.mValue; }
    AnyShape mShape;
    void* m_50 = nullptr;
    const char* mBone;                           // 0x58
    Place mPlace;                                // 0x60
    Vector3f mScale;                             // 0x80
    int mLayer, mGroup;                          // 0x90
};
static_assert(sizeof(ShapeEntry<1>) == 0xa0, "");

template <int N> struct ShapeOwner {
    virtual ~ShapeOwner();
    char _8[0x38];
    unsigned mFlags;                             // 0x40
    char _44[0xa4 - 0x44];
    unsigned mActorFlags;                        // 0xa4
    int mGroup;                                  // 0xa8
};
template <int N> inline bool isAlive(std::shared_ptr<ShapeOwner<N>> p) { return p && !(p->mFlags & 0x40000000); }

struct AttackSettings { char _0[0xd]; unsigned char mKind; };
template <int N> inline int layerOf(std::shared_ptr<ShapeOwner<N>> o, const AttackSettings* s) {
    if (s->mKind == 0x14 || s->mKind == 0x17) return 0x23;
    if (s->mKind == 0xb) return 0x24;
    return o->mActorFlags & 0x2000 ? 0x21 : 0x22;
}
struct ColliderSettings { char _0[0x5d]; bool m_5d; char _5e[0x11]; bool m_6f; };
template <int N> inline int layerOf(std::shared_ptr<ShapeOwner<N>> o, const ColliderSettings* s) {
    int layer = o->mActorFlags & 0x2000 ? 0x80 : 0x40;
    if (s->m_5d) layer |= 0x100;
    if (s->m_6f) layer |= 0x200;
    return layer;
}

template <class S, int N> struct ShapeList {
    virtual ~ShapeList();
    void addShape(const Shape& shape) noexcept;
    void addShape(const Shape& shape, const Place& place) noexcept;
    void addShape(const Shape& shape, const char* bone) noexcept;
    void addShape(const Shape& shape, const char* bone, const Place& place) noexcept;
    template <class... A> __attribute__((always_inline)) void add(const Shape& shape, const A&... place) {
        auto owner = mOwner.lock();
        if (!isAlive<N>(owner)) return;
        int layer = layerOf<N>(owner, mSettings);
        insert(ShapeEntry<N>(shape, place..., layer, owner->mGroup));
    }
    template <class M> __attribute__((always_inline)) void addMeasured(const M& m, const char* bone) noexcept {
        auto owner = mOwner.lock();
        if (!isAlive<N>(owner)) return;
        int layer = layerOf<N>(owner, mSettings), group = owner->mGroup;
        auto shape = m.make();
        Vector3f side = Vector3f::ConstantZero;
        m.place(side);
        Vector3f::Lanes offset = {0.0f, 0.0f, 0.0f, 0.0f};
        offset[0] = m.offset.x; offset[1] = m.offset.y; offset[2] = m.offset.z;
        Quaternion::Lanes rotation = Quaternion::ConstantIdentity.mValue;
        Place place; place.mPosition.mValue = offset; place.mRotation.mValue = rotation;
        insert(ShapeEntry<N>(*shape, bone, side, place, layer, group));
    }
    void addSphere(const char* bone, const SphereMeasures& m) noexcept;
    void addCapsule(const char* bone, const CapsuleMeasures& m) noexcept;
    void addBox(const char* bone, const BoxMeasures& m) noexcept;
    void addBox() noexcept;
    void insert(const ShapeEntry<N>& e) noexcept { mShapes.push_back(e); }
    const S* mSettings;                          // 0x08
    std::weak_ptr<Place> mNode;                  // 0x10
    std::weak_ptr<ShapeOwner<N>> mOwner;         // 0x20
    std::vector<ShapeEntry<N>> mShapes;             // 0x30
};
template <class S, int N> KEEP void ShapeList<S, N>::addShape(const Shape& shape) noexcept { add(shape); }
template <class S, int N> KEEP void ShapeList<S, N>::addShape(const Shape& shape, const Place& place) noexcept { add(shape, place); }
template <class S, int N> KEEP void ShapeList<S, N>::addShape(const Shape& shape, const char* bone) noexcept { add(shape, bone, cIdentity); }
template <class S, int N> KEEP void ShapeList<S, N>::addShape(const Shape& shape, const char* bone, const Place& place) noexcept { add(shape, bone, place); }

template <class S, int N> KEEP void ShapeList<S, N>::addSphere(const char* bone, const SphereMeasures& m) noexcept { addMeasured(m, bone); }
template <class S, int N> KEEP void ShapeList<S, N>::addCapsule(const char* bone, const CapsuleMeasures& m) noexcept { addMeasured(m, bone); }
template <class S, int N> KEEP void ShapeList<S, N>::addBox(const char* bone, const BoxMeasures& m) noexcept { addMeasured(m, bone); }
template <class S, int N> KEEP void ShapeList<S, N>::addBox() noexcept {
    auto owner = mOwner.lock();
    if (!isAlive<N>(owner)) return;
    int layer = layerOf<N>(owner, mSettings), group = owner->mGroup;
    auto shape = std::make_shared<BoxShape>();
    shape->setHalf({0.725f, 0.725f, 0.725f});
    Quaternion::Lanes rotation = Quaternion::ConstantIdentity.mValue;
    Place place; place.mPosition = Vector3f(0.0f, 0.0f, 0.0f); place.mRotation.mValue = rotation;
    insert(ShapeEntry<N>(*shape, nullptr, Vector3f(0.0f, 0.725f, 0.0f), place, layer, group));
}

// 0x10c0410: per::ConvexShape(const Shape&), counted in src/engine/ShapeForms.cpp
// 0x10c0510: per::MeshShape(const Shape&), counted in src/engine/ShapeForms.cpp
// family 0x00cd2e0 _ZN3per8AnyShapeC2ERKNS_5ShapeE
// family 0x00cd4a0 _ZN3per9ShapeListINS_14AttackSettingsELi1EE8addShapeERKNS_5ShapeE
// family 0x00cd8c0 _ZN3per9ShapeListINS_14AttackSettingsELi1EE8addShapeERKNS_5ShapeERKNS_5PlaceE
// family 0x00cdae0 _ZN3per9ShapeListINS_14AttackSettingsELi1EE8addShapeERKNS_5ShapeEPKc
// family 0x00cdd00 _ZN3per9ShapeListINS_14AttackSettingsELi1EE8addShapeERKNS_5ShapeEPKcRKNS_5PlaceE
// OPEN: 0x00df820 _ZN3per9ShapeListINS_16ColliderSettingsELi2EE8addShapeERKNS_5ShapeE
// OPEN: 0x00e0640 _ZN3per9ShapeListINS_16ColliderSettingsELi2EE8addShapeERKNS_5ShapeERKNS_5PlaceE
// OPEN: 0x00e0860 _ZN3per9ShapeListINS_16ColliderSettingsELi2EE8addShapeERKNS_5ShapeEPKc
// OPEN: 0x00e0a70 _ZN3per9ShapeListINS_16ColliderSettingsELi2EE8addShapeERKNS_5ShapeEPKcRKNS_5PlaceE
// family 0x00cd6b0 _ZNSt3__16vectorIN3per10ShapeEntryILi1EEENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
// family 0x00dfa30 _ZNSt3__16vectorIN3per10ShapeEntryILi2EEENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
// OPEN: 0x00ce290 _ZN3per9ShapeListINS_14AttackSettingsELi1EE10addCapsuleEPKcRKNS_15CapsuleMeasuresE
// family 0x00cdf30 _ZN3per9ShapeListINS_14AttackSettingsELi1EE6addBoxEv
// OPEN: 0x00ce680 _ZN3per9ShapeListINS_14AttackSettingsELi1EE9addSphereEPKcRKNS_14SphereMeasuresE
// OPEN: 0x00dfbe0 _ZN3per9ShapeListINS_16ColliderSettingsELi2EE6addBoxEPKcRKNS_11BoxMeasuresE
// OPEN: 0x00dff40 _ZN3per9ShapeListINS_16ColliderSettingsELi2EE10addCapsuleEPKcRKNS_15CapsuleMeasuresE
// OPEN: 0x00e02d0 _ZN3per9ShapeListINS_16ColliderSettingsELi2EE9addSphereEPKcRKNS_14SphereMeasuresE
#define LISTS(S, N) \
    template void ShapeList<S, N>::addShape(const Shape&) noexcept; template void ShapeList<S, N>::addShape(const Shape&, const Place&) noexcept; \
    template void ShapeList<S, N>::addShape(const Shape&, const char*) noexcept; template void ShapeList<S, N>::addShape(const Shape&, const char*, const Place&) noexcept;
template void ShapeList<AttackSettings, 1>::addSphere(const char*, const SphereMeasures&) noexcept; template void ShapeList<AttackSettings, 1>::addCapsule(const char*, const CapsuleMeasures&) noexcept;
template void ShapeList<ColliderSettings, 2>::addSphere(const char*, const SphereMeasures&) noexcept; template void ShapeList<ColliderSettings, 2>::addCapsule(const char*, const CapsuleMeasures&) noexcept;
template void ShapeList<ColliderSettings, 2>::addBox(const char*, const BoxMeasures&) noexcept;
template void ShapeList<AttackSettings, 1>::addBox() noexcept;
LISTS(AttackSettings, 1)
LISTS(ColliderSettings, 2)
}
