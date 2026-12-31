// nn::atk::Sound3DListener: the ear that hears the sounds with a place. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Sound3DListener.h"
#include "sdk/atk_Sound3DAlignment.h"
namespace nn { namespace atk {
// 0x10e0e60 _ZN2nn3atk15Sound3DListenerC2Ev
Sound3DListener::Sound3DListener() : interiorSize(1.0f), maxVolumeDistance(1.0f), unitDistance(1.0f), p6c(0.0f), unitBiquadValue(0.5f), maxBiquadValue(1.0f), flags(1), isPositionReset(true) {
    CheckAlignment(&matrix.row[0]); CheckAlignment(&position); CheckAlignment(&velocity);
    velocity.v = Float32x4(); position.v = Float32x4(); matrix.row[3].v = Float32x4(); matrix.row[2].v = Float32x4(); matrix.row[1].v = Float32x4(); matrix.row[0].v = Float32x4();
}
// OPEN 0x10e0ef0 _ZN2nn3atk15Sound3DListener9SetMatrixERKNS0_10Matrix4x3fE: the order of the loads of the matrix
// The order of the loads differs: the game takes all four rows into registers first and copies the matrix last.
void Sound3DListener::SetMatrix(const Matrix4x3f& m) {
    const Float32x4 r0 = m.row[0].v, r1 = m.row[1].v, r2 = m.row[2].v, t = m.row[3].v;
    const float x = -(r0[0] * t[0] + r0[1] * t[1] + r0[2] * t[2]); const float y = -(r1[0] * t[0] + r1[1] * t[1] + r1[2] * t[2]); const float z = -(r2[0] * t[0] + r2[1] * t[1] + r2[2] * t[2]);
    const Float32x4 last = position.v; const Float32x4 now = { x, y, z, 0.0f }; position.v = now; matrix = m;
    if (isPositionReset) { isPositionReset = false; } else { velocity.v = now - last; }
}
// 0x10e0fc0 _ZN2nn3atk15Sound3DListener11SetVelocityERKNS0_8Vector3fE
void Sound3DListener::SetVelocity(const Vector3f& v) { velocity = v; }
// 0x10e0fe0 _ZN2nn3atk15Sound3DListener15SetInteriorSizeEf
void Sound3DListener::SetInteriorSize(float value) { interiorSize = value; }
// 0x10e0ff0 _ZN2nn3atk15Sound3DListener20SetMaxVolumeDistanceEf
void Sound3DListener::SetMaxVolumeDistance(float value) { maxVolumeDistance = value; }
// 0x10e1000 _ZN2nn3atk15Sound3DListener15SetUnitDistanceEf
void Sound3DListener::SetUnitDistance(float value) { unitDistance = value; }
} }
