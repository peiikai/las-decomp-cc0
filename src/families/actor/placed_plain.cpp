// A thing put somewhere without rotation and scale. Names are guesses.
#include "actor/Matrix.h"

namespace nn { namespace util { struct __attribute__((visibility("default"))) Quaternion { Vector3f::Lanes mValue; static const Quaternion ConstantIdentity; }; }}
namespace per {
struct Placed {
    void placeAt(Lanes position) { mMatrix = Matrix4x3::make(nn::util::Vector3f::ConstantOne.mValue, nn::util::Quaternion::ConstantIdentity.mValue, position); }
    void* _0[2];
    Matrix4x3 mMatrix;                                                                    // 0x10
};
void placePlain(Placed& thing, Lanes position) { thing.placeAt(position); }
}
// family 0x1083ff0 _ZN3per10placePlainERNS_6PlacedE13__Float32x4_t
