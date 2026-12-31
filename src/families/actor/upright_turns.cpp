// Turns made of angles. The names are guesses.
// build: lto angles.cpp
#include "actor/Angles.h"

// family 0x07c58a0 _Z11uprightTurnj
__attribute__((used)) nn::util::Quaternion uprightTurn(unsigned angle) { return fromAngles(nn::util::Vector3f(0.0f, angle * 1.4629181e-09f, 0.0f)); }  // a full turn is 2^32

// family 0x0c22ed0 _Z8leanBackv
__attribute__((used)) nn::util::Quaternion leanBack() { return fromAngles(nn::util::Vector3f(radians(340.0f), 0.0f, 0.0f)); }

// Something in the scene that can be turned.
struct Turnable {
    void turnTo(const nn::util::Quaternion& turn);  // 0xfb73c0
};
// family 0x07cc790 _Z11turnUprightjP8Turnable
__attribute__((used)) void turnUpright(unsigned angle, Turnable* thing) {
    const nn::util::Quaternion turn = fromAngles(nn::util::Vector3f(0.0f, angle * 1.4629181e-09f, 0.0f));
    if (thing) thing->turnTo(turn);
}
