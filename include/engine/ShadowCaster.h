#ifndef ENGINE_SHADOWCASTER_H
#define ENGINE_SHADOWCASTER_H
// Parts of the test whether something that is not seen throws a shadow into the picture. All names are ours.
#include "engine/GraphicsFrame.h"

namespace engine {
struct Point {
    float operator[](int i) const { return v[i]; }
    float32x4_t v;
};
// Whether one plane has both points outside. In a source of its own: the arguments were turned around as if it had been simplified alone.
bool isOutside(const ViewFrustum& frustum, Point from, Point to) noexcept;
bool castsShadow(const ViewFrustum& frustum, float32x4_t center, float radius, float32x4_t direction) noexcept;
}  // namespace engine
#endif
