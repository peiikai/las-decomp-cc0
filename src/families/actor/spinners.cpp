// Something that turns twenty degrees with every step. All names are guesses.
// build: lto spinner_node.cpp
// flags: -g
#include "actor/Angles.h"

struct TurnedNode {
    void moved();                                                       // 0x0fb6b70
    void setRotation(const nn::util::Quaternion& rotation);

    char _0[0x90];
    nn::util::Quaternion mRotation;  // 0x90
};

const float kTurnToRadians = 1.4629181e-09f;  // a full turn is 2^32

struct Spinner {
    __attribute__((used)) void step();

    char _0[0x2b8];
    TurnedNode* mNode;  // 0x2b8
    char _2c0[0x214];
    unsigned mTurn;     // 0x4d4
};

// Twenty degrees more.
// family 0x0d621d0 _ZN7Spinner4stepEv
void Spinner::step() {
    mTurn += 0x0e38e390;
    mNode->setRotation(aroundAxis(nn::util::Vector3f::ConstantUnitY, mTurn * kTurnToRadians));
}

