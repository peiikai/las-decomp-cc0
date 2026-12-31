#pragma once
// The form of a shape of PhysX, copied out of it or to be put into it. Names are ours, those of PhysX are from its headers.
#include "engine/SceneBody.h"

namespace nn { namespace cstd { bool IsNan(float value) noexcept; bool IsInf(float value) noexcept; } }

namespace physx {
struct PxGeometryType { enum Enum { eSPHERE, ePLANE, eCAPSULE, eBOX, eCONVEXMESH, eTRIANGLEMESH }; };
class PxGeometry {
public:
    PxGeometryType::Enum getType() const { return mType; }

protected:
    PxGeometry(PxGeometryType::Enum type) : mType(type) {}
    PxGeometryType::Enum mType;
};
inline bool PxIsFinite(float value) { return !nn::cstd::IsNan(value) && !nn::cstd::IsInf(value); }
class PxBoxGeometry : public PxGeometry {
public:
    PxBoxGeometry() : PxGeometry(PxGeometryType::eBOX), halfExtents{0, 0, 0} {}
    bool isValid() const noexcept;           // 0x10c0220
    PxVec3 halfExtents;
};
class PxSphereGeometry : public PxGeometry {
public:
    PxSphereGeometry() : PxGeometry(PxGeometryType::eSPHERE), radius(0) {}
    float radius;
};
class PxCapsuleGeometry : public PxGeometry {
public:
    PxCapsuleGeometry() : PxGeometry(PxGeometryType::eCAPSULE), radius(0), halfHeight(0) {}
    bool isValid() const noexcept;           // 0x10c0300
    float radius, halfHeight;
};
struct PxMeshScale {                    // x and y of the turn are zero only where the whole geometry was cleared before
    PxMeshScale() : scale(PxVec3{1, 1, 1}) {
        rotation.z = 0;
        rotation.w = 1;
    }
    PxVec3 scale;
    PxQuat rotation;
};
template <unsigned N> struct PxPadding {
    PxPadding() { for (unsigned i = 0; i < N; i++) mPadding[i] = 0; }
    uint8_t mPadding[N];
};
struct PxScaledGeometry {               // what forms with a mesh have first; made with (), so it is cleared first
    PxGeometryType::Enum type = PxGeometryType::eTRIANGLEMESH;
    PxMeshScale scale;
    uint32_t meshFlags = 0;             // one byte of flags and three of padding in PhysX
};
struct PxTriangleMeshGeometry : PxScaledGeometry {
    PxTriangleMeshGeometry(PxTriangleMesh* mesh) : PxScaledGeometry(), triangleMesh(mesh) {}
    operator const PxGeometry&() const { return *reinterpret_cast<const PxGeometry*>(static_cast<const PxScaledGeometry*>(this)); }
    PxTriangleMesh* triangleMesh;       // +0x28
};
struct PxFullMeshScale : PxMeshScale {
    PxFullMeshScale() { rotation.x = rotation.y = 0; }
    PxFullMeshScale& operator=(const PxFullMeshScale& other) {
        scale.x = other.scale.x; scale.y = other.scale.y; scale.z = other.scale.z;
        rotation.x = other.rotation.x; rotation.y = other.rotation.y; rotation.z = other.rotation.z; rotation.w = other.rotation.w;
        return *this;
    }
};
struct PxPlaneGeometry : PxGeometry { PxPlaneGeometry() : PxGeometry(PxGeometryType::ePLANE) {} };
struct PxFullTriangleGeometry {         // a form with a triangle mesh with every member written
    operator const PxGeometry&() const { return *reinterpret_cast<const PxGeometry*>(this); }
    PxGeometryType::Enum type = PxGeometryType::eTRIANGLEMESH;
    PxFullMeshScale scale;
    uint8_t meshFlags = 0;              // +0x20
    PxPadding<3> _21;
    void* triangleMesh = nullptr;       // +0x28
};
struct PxConvexMeshGeometry {
    operator const PxGeometry&() const { return *reinterpret_cast<const PxGeometry*>(this); }
    PxGeometryType::Enum type = PxGeometryType::eCONVEXMESH;
    PxFullMeshScale scale;
    void* convexMesh = nullptr;         // +0x20
    uint8_t meshFlags = 0;
    PxPadding<3> _29;
};
}  // namespace physx

namespace engine {
class ShapeGeometry {
public:
    ShapeGeometry(uint8_t type) : mType(type) {}
    virtual ~ShapeGeometry() {}
    virtual const physx::PxGeometry& get() const noexcept = 0;
    uint8_t mType;
};
class BoxGeometry : public ShapeGeometry {              // vtable 0x1c50af8
public:
    static const physx::PxGeometryType::Enum cType = physx::PxGeometryType::eBOX;
    BoxGeometry() : ShapeGeometry(cType) { mGeometry = &mOwn; }
    BoxGeometry(const physx::PxShape* shape) noexcept : ShapeGeometry(cType) {
        mGeometry = &mOwn;
        shape->getBoxGeometry(&mOwn);
    }
    BoxGeometry(const BoxGeometry& other) noexcept : ShapeGeometry(cType) {
        mGeometry = &mOwn;
        setHalf(other.mGeometry->halfExtents);
    }
    ~BoxGeometry() override {}
    const physx::PxGeometry& get() const noexcept override { return *mGeometry; }
    void setHalf(physx::PxVec3 half) { mOwn.halfExtents = half; }
    physx::PxBoxGeometry* mGeometry;    // +0x10
    physx::PxBoxGeometry mOwn;
};
class SphereGeometry : public ShapeGeometry {
public:
    static const physx::PxGeometryType::Enum cType = physx::PxGeometryType::eSPHERE;
    SphereGeometry() : ShapeGeometry(cType) { mGeometry = &mOwn; }
    SphereGeometry(const physx::PxShape* shape) noexcept : ShapeGeometry(cType) {
        mGeometry = &mOwn;
        shape->getSphereGeometry(&mOwn);
    }
    SphereGeometry(const SphereGeometry& other) noexcept : ShapeGeometry(cType) {
        mGeometry = &mOwn;
        mOwn.radius = other.mGeometry->radius;
    }
    ~SphereGeometry() override {}
    const physx::PxGeometry& get() const noexcept override { return *mGeometry; }
    physx::PxSphereGeometry* mGeometry;
    physx::PxSphereGeometry mOwn;
};
class CapsuleGeometry : public ShapeGeometry {          // vtable 0x1c50b20
public:
    static const physx::PxGeometryType::Enum cType = physx::PxGeometryType::eCAPSULE;
    CapsuleGeometry() : ShapeGeometry(cType), mGeometry(&mOwn) {}
    CapsuleGeometry(const physx::PxShape* shape) noexcept : ShapeGeometry(cType), mGeometry(&mOwn) { shape->getCapsuleGeometry(&mOwn); }
    CapsuleGeometry(const CapsuleGeometry& other) noexcept : ShapeGeometry(cType) {
        mGeometry = &mOwn;
        mOwn.radius = other.mGeometry->radius;
        mOwn.halfHeight = other.mGeometry->halfHeight;
    }
    ~CapsuleGeometry() override {}
    const physx::PxGeometry& get() const noexcept override { return *mGeometry; }
    physx::PxCapsuleGeometry* mGeometry;
    physx::PxCapsuleGeometry mOwn;
};
class ConvexGeometry : public ShapeGeometry {           // vtable 0x1c50b48
public:
    static const physx::PxGeometryType::Enum cType = physx::PxGeometryType::eCONVEXMESH;
    ConvexGeometry() : ShapeGeometry(cType), mOwn() { mGeometry = &mOwn; }
    ConvexGeometry(const physx::PxShape* shape) : ShapeGeometry(cType), mOwn() {
        mGeometry = &mOwn;
        shape->getConvexMeshGeometry(&mOwn);
    }
    ConvexGeometry(const ConvexGeometry& other) noexcept : ShapeGeometry(cType), mOwn() {
        mGeometry = &mOwn;
        const physx::PxConvexMeshGeometry& from = *other.mGeometry;
        mOwn.convexMesh = from.convexMesh;
        mOwn.scale = from.scale;
        mOwn.meshFlags = from.meshFlags;
    }
    ~ConvexGeometry() override {}
    const physx::PxGeometry& get() const noexcept override { return *mGeometry; }
    physx::PxConvexMeshGeometry* mGeometry;
    physx::PxConvexMeshGeometry mOwn;
};
class MeshGeometry : public ShapeGeometry {             // vtable 0x1c50bc0
public:
    static const physx::PxGeometryType::Enum cType = physx::PxGeometryType::eTRIANGLEMESH;
    MeshGeometry() : ShapeGeometry(cType), mOwn() { mGeometry = &mOwn; }
    MeshGeometry(const physx::PxShape* shape) : ShapeGeometry(cType), mOwn() {
        mGeometry = &mOwn;
        shape->getTriangleMeshGeometry(&mOwn);
    }
    MeshGeometry(const MeshGeometry& other) noexcept : ShapeGeometry(cType), mOwn() {
        mGeometry = &mOwn;
        const physx::PxFullTriangleGeometry& from = *other.mGeometry;
        mOwn.meshFlags = from.meshFlags;
        mOwn.scale = from.scale;
        mOwn.triangleMesh = from.triangleMesh;
    }
    ~MeshGeometry() override {}
    const physx::PxGeometry& get() const noexcept override { return *mGeometry; }
    physx::PxFullTriangleGeometry* mGeometry;
    physx::PxFullTriangleGeometry mOwn;
};
class PlaneGeometry : public ShapeGeometry {            // vtable 0x1c50b70
public:
    static const physx::PxGeometryType::Enum cType = physx::PxGeometryType::ePLANE;
    PlaneGeometry() : ShapeGeometry(cType) { mGeometry = &mOwn; }
    PlaneGeometry(const physx::PxShape* shape) : ShapeGeometry(cType) {
        mGeometry = &mOwn;
        shape->getPlaneGeometry(&mOwn);
    }
    PlaneGeometry(const PlaneGeometry&) noexcept : ShapeGeometry(cType) { mGeometry = &mOwn; }
    ~PlaneGeometry() override {}
    const physx::PxGeometry& get() const noexcept override { return *mGeometry; }
    physx::PxPlaneGeometry* mGeometry;
    physx::PxPlaneGeometry mOwn;
};
// Room for the form of a shape, whatever it is.
class AnyGeometry {                     // size 0x50
public:
    AnyGeometry(const std::shared_ptr<PhysicsShape>& shape) noexcept;       // 0x10c4ca0
    alignas(16) char mRoom[0x50];
};
// The form of a shape; an empty one if it has another form.
template <class T> inline T readForm(const physx::PxShape* shape) noexcept { return T(shape); }
template <class T> inline T PhysicsShape::getGeometry() const noexcept {
    T found = readForm<T>(mShape);
    if (found.mType == uint8_t(mShape->getGeometryType())) return readForm<T>(mShape);
    return T();
}
inline void PhysicsShape::setGeometry(const ShapeGeometry& geometry) noexcept { mShape->setGeometry(geometry.get()); }
}  // namespace engine
