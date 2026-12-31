// An enemy lies on the ground, wobbles and gets up again. All names are ours.
#include "enemy/EnemyParts.h"
#include "game/World.h"

// The body then touches nothing but the layers of the level.
static void keepLevel(std::shared_ptr<Body> body) noexcept {
    if (!body) return;
    for (unsigned i = 0; i < body->countShapes(); ++i) {
        CollisionFilter filter = body->filter(i);
        filter.limitMask(0x146c000);
        body->setFilter(i, filter);
    }
}

// NON_MATCHING 0x07cb6d0 _ZN10WobblePart4moveER5Actor: inlined in its caller
bool WobblePart::move(Actor& actor) {
    if (mStep == 0) {
        if (mTimer.mFrame < mTimer.mFrames) {
            ++mTimer.mFrame;
            return true;
        }
        stopStars(actor);
        mShake.start(actor.worldPosition());
        ++mStep;
        return true;
    }
    return !mShake.update();
}

// Open: the game unrolls the first round of the loop in keepLevel(). For that the call of filter() must still be a call when the loop is
// handled, so probably a second function in this file uses keepLevel(), too (0x07d4640, DefeatPart::leave).
// NON_MATCHING 0x07cb960 _ZN10WobblePart5leaveER5Actor
void WobblePart::leave(Actor& actor) {
    std::shared_ptr<Body> body = findPart<Body>(actor);
    if (isInScene(body)) {
        keepLevel(body);
        addToMask(body, mMask);
    }
    stopStars(actor);
    mShake.stop();
}
