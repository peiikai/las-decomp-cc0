// Collects the parts of a model that shake.
#include "enemy/Shake.h"
#include <functional>

// Calls the function for every node of the model until it returns false.
void visitNodes(Actor& actor, const std::function<bool(const std::shared_ptr<Transform>&)>& function);  // 0x001fa90, a guess

// 0x07c5ec0 _ZN5Shake5setUpER5Actor
// NON_MATCHING 0x07c6050 the call operator of the function: the growth of the vector is inlined in the game, 151 words
void Shake::setUp(Actor& actor) {
    mParts.clear();
    visitNodes(actor, [this](const std::shared_ptr<Transform>& node) {
        if (node->mFlags & 1) mParts.push_back(std::make_unique<Part>(node));
        return true;
    });
}
