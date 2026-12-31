#pragma once
#include <memory>
#include <vector>
#include "game/Transform.h"

// All names in this header are ours.

// Shakes the parts of a model from side to side. The swing gets smaller every frame.
class Shake {
public:
    struct Part {
        explicit Part(const std::shared_ptr<Transform>& node) : mNode(node), mRest(node->mPosition) {}

        std::weak_ptr<Transform> mNode;
        nn::util::Vector3f mRest;  // 0x10, position when nothing shakes
    };

    void setUp(Actor& actor);  // 0x07c5ec0, collects the parts

    void start(const nn::util::Vector3f& position);  // 0x07c62b0

    // One step. True when the shaking is over.
    bool update();
    static void move(const std::unique_ptr<Part>* begin, const std::unique_ptr<Part>* end, const nn::util::Vector3f& offset);
    void stop() {
        mSwing = 0.0f;
        move(mParts.data(), mParts.data() + mParts.size(), nn::util::Vector3f::ConstantZero);
    }

    void* _0;
    std::vector<std::unique_ptr<Part>> mParts;  // 0x08
    unsigned mAngle;   // 0x20, a full turn is 2^32
    float mSwing;      // 0x24
    float mFirstSwing; // 0x28
    float mDecrease;   // 0x2c
};
