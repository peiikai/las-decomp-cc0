// Components with one PhysX shape. Names are guesses; offsets from the game. Include "actor/Part.h" first.
#pragma once
#include "nn/Vector3f.h"

namespace per {
using nn::util::Vector3f;
struct PhysicsWorld;
struct Matrix { Vector3f mRows[3]; };
extern const Matrix cIdentity;                   // 0x1cc6e10

struct Listener { virtual ~Listener(); };
template <int N> struct NodeBody : PartOf<N> {
    // 13 more virtual functions, not looked at
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6();
    virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11(); virtual void slot12();
    char _88[0x148 - 0x88];
};
template <int N> struct alignas(16) ColliderBase : NodeBody<N>, Listener {        // Listener at 0x148
    ColliderBase(const NodeArg<ParentOf<N>>& arg, const std::weak_ptr<PhysicsWorld>& world);              // 0x10b9b20
    virtual ~ColliderBase();
    char _150[0x270 - 0x150];
};

// A shape and the PhysX geometry behind it.
struct Shape {
    enum Kind : unsigned char { cSphere, cPlane, cCapsule, cBox };
    Shape(Kind kind) : mKind(kind) {}
    virtual ~Shape();
    Kind mKind;                                  // 0x08
    void* mData;                                 // 0x10
};
struct Size {
    float x, y, z;
    void set(const Vector3f& v) {
        *(Vector3f::HalfLanes*)&x = __builtin_shufflevector(v.mValue, v.mValue, 0, 1);
        z = v.mValue[2];
    }
};
struct BoxShape : Shape {                        // vtable 0x1c50af8
    BoxShape() : Shape(cBox) { mData = &mBox; mGroup = 1; mLayer = 0xb; }
    explicit BoxShape(const Size& half) : Shape(cBox), mBox{cBox, half} { mData = &mBox; mGroup = 1; mLayer = 0xb; }
    ~BoxShape();
    void setHalf(Size half) { mBox.mHalf = half; }
    struct alignas(8) Box { int mKind = cBox; Size mHalf; Box() {} Box(int k, const Size& h) : mKind(k), mHalf(h) {} } mBox;                 // 0x18
    unsigned char mGroup, mLayer;      // 0x28
};
struct Surface {
    float mStaticFriction = 0.5f, mDynamicFriction = 0.5f, mBounce = 0.1f;
    int _c = 0;
    std::shared_ptr<void> mMaterial;
};
struct SphereShape : Shape {                     // vtable 0x1c50b98
    SphereShape() : Shape(cSphere) { mData = &mSphere; mGroup = 1; mLayer = 0xb; }
    ~SphereShape();
    union { long mAll = 0; struct { int mKind; float mRadius; } mSphere; };        // 0x18
    unsigned char mGroup, mLayer;      // 0x20
};
struct CapsuleShape : Shape {                    // vtable 0x1c50b20
    CapsuleShape() : Shape(cCapsule) { mData = &mCapsule; mGroup = 1; mLayer = 0xb; }
    ~CapsuleShape();
    struct alignas(8) Capsule { int mKind = cCapsule; float mRadius = 0, mHalfHeight = 0; } mCapsule;          // 0x18
    unsigned char mGroup, mLayer;      // 0x28
};
#define ARG const NodeArg<ParentOf<N>>& arg, const std::weak_ptr<PhysicsWorld>& world
template <int N> struct BoxCollider : ColliderBase<N> {                            // vtable 0x1c4fd68, 0x320 bytes
    BoxCollider(ARG, const Vector3f& half, unsigned char group, unsigned char layer = 0xb) : ColliderBase<N>(arg, world) {
        mShape.mBox.mHalf.set(half);
        mShape.mGroup = group;
        mShape.mLayer = layer;
    }
    BoxCollider(ARG, const Shape& shape, unsigned char group, unsigned char layer = 0xb) : ColliderBase<N>(arg, world), mShape(Size{0, 0, 0}) {
        mShape.setHalf(static_cast<const BoxShape::Box*>(shape.mData)->mHalf);
        mShape.mGroup = group;
        mShape.mLayer = layer;
    }
    BoxCollider(ARG, const Shape& shape, const Matrix& matrix, unsigned char group, unsigned char layer = 0xb) : ColliderBase<N>(arg, world), mShape(Size{0, 0, 0}) {
        mShape.setHalf(static_cast<const BoxShape::Box*>(shape.mData)->mHalf);
        mMatrix = matrix;
        mShape.mGroup = group;
        mShape.mLayer = layer;
    }
    ~BoxCollider();
    BoxShape mShape;                             // 0x270
    Matrix mStart = cIdentity, mMatrix = cIdentity;              // 0x2a0, 0x2d0
    Surface mSurface;                            // 0x300
};
template <int N> struct SphereCollider : ColliderBase<N> {                         // vtable 0x1c50828, 0x320 bytes
    SphereCollider(ARG, float radius, unsigned char group, unsigned char layer = 0xb) : ColliderBase<N>(arg, world) {
        mShape.mSphere.mRadius = radius;
        mShape.mGroup = group;
        mShape.mLayer = layer;
    }
    ~SphereCollider();
    alignas(16) SphereShape mShape;              // 0x270
    Matrix mStart = cIdentity, mMatrix = cIdentity;              // 0x2a0, 0x2d0
    Surface mSurface;                            // 0x300
};
template <int N> struct CapsuleCollider : ColliderBase<N> {                        // vtable 0x1c4fed0, 0x320 bytes
    CapsuleCollider(ARG, const Shape& shape, unsigned char group, unsigned char layer = 0xb) : ColliderBase<N>(arg, world) {
        mShape.mCapsule.mRadius = static_cast<const CapsuleShape::Capsule*>(shape.mData)->mRadius;
        mShape.mCapsule.mHalfHeight = static_cast<const CapsuleShape::Capsule*>(shape.mData)->mHalfHeight;
        mShape.mGroup = group;
        mShape.mLayer = layer;
    }
    CapsuleCollider(ARG, float radius, float height, unsigned char group, unsigned char layer = 0xb) : ColliderBase<N>(arg, world) {
        mShape.mCapsule.mRadius = radius;
        mShape.mCapsule.mHalfHeight = height * 0.5f;
        mShape.mGroup = group;
        mShape.mLayer = layer;
    }
    ~CapsuleCollider();
    CapsuleShape mShape;                         // 0x270
    Matrix mStart = cIdentity, mMatrix = cIdentity;              // 0x2a0, 0x2d0
    Surface mSurface;                            // 0x300
};
struct Mesh;
// A collider whose shape comes from a file.
template <int N> struct MeshCollider : ColliderBase<N> {                           // vtable 0x1c506c0, 0x290 bytes
    MeshCollider(ARG, std::shared_ptr<Mesh> mesh, unsigned char layer, unsigned char group) : ColliderBase<N>(arg, world), mMesh(mesh), mGroup(group), mLayer(layer) {}
    ~MeshCollider();
    std::shared_ptr<Mesh> mMesh;                 // 0x270
    unsigned char mGroup, mLayer;                // 0x280
};
template <int N> struct RangeCollider : ColliderBase<N> {                          // vtable 0x1b5f5e0, 0x280 bytes
    RangeCollider(ARG, const long& a, const long& b) : ColliderBase<N>(arg, world), m_270(a), m_278(b) {}
    ~RangeCollider();
    long m_270, m_278;
};
#undef ARG
}
