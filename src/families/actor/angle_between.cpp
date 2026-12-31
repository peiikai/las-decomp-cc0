// Angle between where a thing looks and the way from one place to another. Names are guesses.
#include <math.h>
#include "actor/Matrix.h"

namespace per {
inline float clamp(float x) {
    if (x < 0.0f) x = 0.0f;
    else if (x > 1.0f) x = 1.0f;
    return x;
}
float angleTo(Lanes from, Lanes rotation, Lanes to) {
    Lanes ahead = rotate(rotation, Lanes{0, 0, 1, 0}), a = normalized(ahead);
    if (dot(ahead, ahead) == 0.0f) return 0.0f;
    Lanes way = to - from, b = normalized(way);
    if (dot(way, way) == 0.0f) return 0.0f;
    return acosf(clamp(dot(a, b)));
}
}
// family 0x0c238c0 _ZN3per7angleToE13__Float32x4_tS0_S0_
