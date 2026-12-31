// The part of spinners.cpp that the game has in another file: it was put into the caller only at link time.
#include "actor/Angles.h"

struct TurnedNode {
    void moved();                                                       // 0x0fb6b70
    void setRotation(const nn::util::Quaternion& rotation);

    char _0[0x90];
    nn::util::Quaternion mRotation;  // 0x90
};
void TurnedNode::setRotation(const nn::util::Quaternion& rotation) {
    mRotation = rotation;
    moved();
}
