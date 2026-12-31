// build: lto
// Bodies of PhysX in the scene with one shape: its size is read and changed.
#include "engine/ShapeGeometry.h"

#define USED __attribute__((used))
using namespace physx;

namespace engine {
class BoxBody : public SceneBody {
public:
    void setSize(const Vector3f& halfSize);
    Vector3f getSize() const;
};
class CapsuleBody : public SceneBody {
public:
    void setSize(float radius, float height);
};
// 0x10b3dc0 _ZN6engine7BoxBody7setSizeERKN2nn4util8Vector3fE
USED void BoxBody::setSize(const Vector3f& halfSize) {
    const std::shared_ptr<PhysicsShape>& shape = getActor()->getShape(0);
    BoxGeometry box = shape->getGeometry<BoxGeometry>();
    if (!box.mGeometry->isValid()) return;
    box.mGeometry->halfExtents = PxVec3{halfSize.GetX(), halfSize.GetY(), halfSize.GetZ()};
    shape->setGeometry(box);
}
// 0x10b3f50 _ZNK6engine7BoxBody7getSizeEv
USED Vector3f BoxBody::getSize() const {
    const std::shared_ptr<PhysicsShape>& shape = getActor()->getShape(0);
    BoxGeometry box = shape->getGeometry<BoxGeometry>();
    if (!box.mGeometry->isValid()) return Vector3f::ConstantZero;
    const PxVec3& size = box.mGeometry->halfExtents;
    return Vector3f(size.x, size.y, size.z);
}
// 0x10b4b00 _ZN6engine11CapsuleBody7setSizeEff
USED void CapsuleBody::setSize(float radius, float height) {
    const std::shared_ptr<PhysicsShape>& shape = getActor()->getShape(0);
    CapsuleGeometry capsule = shape->getGeometry<CapsuleGeometry>();
    if (!capsule.mGeometry->isValid()) return;
    capsule.mGeometry->radius = radius;
    capsule.mGeometry->halfHeight = height * 0.5f;
    shape->setGeometry(capsule);
}
}  // namespace engine
