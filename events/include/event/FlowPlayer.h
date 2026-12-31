#pragma once
#include "event/EventArgs.h"
#include "game/Tasks.h"
#include "nn/Vector3f.h"
#include "util/FixedString.h"

namespace event {

// Runs event flows (class and member names are guesses).
class FlowPlayer {
public:
    // Goes to a level when the flow is over. The names "$QUIT" and "$ENDING" leave the game.
    void requestJump(const ore::StringView& level, const ore::StringView& locator, const nn::util::Vector3f& position);  // 0x081b950

    void requestWarp(const ore::StringView& locator, const nn::util::Vector3f& position) {
        requestJump({}, locator, position);  // stays in the level
    }

    void skip();  // 0x081aec0

    char _00[0x40];
    std::shared_ptr<ActionTask> mTask;  // 0x40
    char _50[0x50];
    int mReturnValue;                   // 0xa0
    char _a4[4];
    FixedString<64> mLevel;             // 0xa8
    FixedString<64> mLocator;           // 0xf0
    nn::util::Vector3f mPosition;       // 0x140
    char _150[0x31];
    bool mIsOver;                       // 0x181
};
static_assert(__builtin_offsetof(FlowPlayer, mIsOver) == 0x181, "layout");

}  // namespace event
