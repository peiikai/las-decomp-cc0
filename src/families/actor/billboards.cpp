// level: O3
// The axes of a flat particle that turns to the viewer, in four ways. From the effects library of the SDK (a table of these is at 0x165f3e0); names are guesses.
#include "actor/Matrix.h"

namespace per {
struct Axes { Lanes x, y, z; };
struct Motion { char _0[0x10]; HalfLanes mWay; };
inline Lanes at(float x, float y, float z) { return nn::util::Vector3f(x, y, z).mValue; }
inline Lanes normalizedOr(const Lanes& v, const Lanes& other) {
    Lanes n = normalized(v);
    if (dot(v, v) > 0.0f) return n;
    return other;
}
// Keeps its y axis.
void alongY(Axes& out, const Matrix4x3& view, const Matrix4x3& thing) {
    Matrix4x3 seen = multiply(thing, view);
    Lanes v = seen.mRows[1], across = at(v[1], -v[0], 0);
    Lanes y = normalizedOr(v, at(0, 1, 0));
    Lanes side = dot(v, v) > 0.0f ? across : at(1, 0, 0);
    Lanes x, z, n = normalized(side);
    if (dot(side, side) > 0.0f) {
        x = n;
        z = cross(x, y);
    } else {
        z = at(0, -y[2], 0);
        x = at(1, 0, 0);
    }
    out = Axes{x, y, z};
}
// Looks at the eye, upright as the thing.
void toEyeUpright(Axes& out, const Matrix4x3& view, const Matrix4x3& thing) {
    Matrix4x3 seen = multiply(thing, view);
    Lanes z = normalizedOr(seen.mRows[3] * at(-1, -1, -1), at(0, 0, 1));
    Lanes c = cross(seen.mRows[1], z), x, y, n = normalized(c);
    if (dot(c, c) > 0.0f) {
        x = n;
        y = cross(z, x);
    } else {
        Lanes other = at(z[2], 0, -z[0]), m = normalized(other);
        if (dot(other, other) > 0.0f) {
            x = m;
            y = cross(z, x);
        } else {
            y = at(0, 0, -z[1]);
            x = at(1, 0, 0);
        }
    }
    out = Axes{x, y, z};
}
// Looks at the eye, upright along its way over the screen.
void toEyeAlongWay(Axes& out, const Matrix4x3& view, const Matrix4x3& thing, const Motion& motion) {
    Matrix4x3 seen = multiply(thing, view);
    Lanes z = normalizedOr(seen.mRows[3] * at(-1, -1, -1), at(0, 0, 1));
    Lanes c = cross(vcombine_f32(motion.mWay, HalfLanes{0, 0}), z), x, y, n = normalized(c);
    if (dot(c, c) > 0.0f) {
        x = n;
        y = cross(z, x);
    } else {
        Lanes other = at(z[2], 0, -z[0]), m = normalized(other);
        if (dot(other, other) > 0.0f) {
            x = m;
            y = cross(z, x);
        } else {
            y = at(0, 0, -z[1]);
            x = at(1, 0, 0);
        }
    }
    out = Axes{x, y, z};
}
// Keeps its y axis and looks at the eye.
void alongYToEye(Axes& out, const Matrix4x3& view, const Matrix4x3& thing) {
    Matrix4x3 seen = multiply(thing, view);
    Lanes eye = seen.mRows[3] * at(-1, -1, -1);
    Lanes y = normalizedOr(seen.mRows[1], at(0, 1, 0));
    Lanes c = cross(y, eye), x, z, n = normalized(c);
    if (dot(c, c) > 0.0f) {
        x = n;
        z = cross(x, y);
    } else {
        Lanes other = at(y[1], -y[0], 0), m = normalized(other);
        if (dot(other, other) > 0.0f) {
            x = m;
            z = cross(x, y);
        } else {
            z = at(0, -y[2], 0);
            x = at(1, 0, 0);
        }
    }
    out = Axes{x, y, z};
}
}
// family 0x113b660 _ZN3per6alongYERNS_4AxesERK9Matrix4x3S4_
// family 0x113aeb0 _ZN3per12toEyeUprightERNS_4AxesERK9Matrix4x3S4_
// family 0x113b240 _ZN3per13toEyeAlongWayERNS_4AxesERK9Matrix4x3S4_RKNS_6MotionE
// family 0x113b060 _ZN3per11alongYToEyeERNS_4AxesERK9Matrix4x3S4_
