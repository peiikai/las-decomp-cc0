// Building blocks that every enemy class shares.
#include "enemy/EnemyParts.h"

// One step of shrinking. True while there is something left to see.
static inline bool shrink(Actor& actor, StepCounter& counter) {
    nn::util::Vector3f scale;
    scale.mValue = actor.worldScale().mValue * 0.5f;
    actor.setWorldScale(scale);
    return counter.advance() || scale.lengthSquared() > 1e-4f;
}

// 0x07d64f0 _ZN10VanishPart4moveER5Actor
bool VanishPart::move(Actor& actor) { return shrink(actor, mCounter); }

// 0x07c9580 _ZN10ShrinkPart4moveER5Actor
bool ShrinkPart::move(Actor& actor) { return shrink(actor, mCounter); }

// 0x07cbdb0 _ZN10WobblePart7restartER5Actor
void WobblePart::restart(Actor& actor) {
    if (mShake.mSwing <= __FLT_MIN__) return;
    mShake.stop();
    removeFromPhysics(actor);
    mStep = 0;
    mTimer.start(120);
}

// 0x07c68d0 _ZN10BouncePart4moveER5Actor
bool BouncePart::move(Actor& actor) {
    if (mStep == 0) {
        if (!KnockbackPart::move(actor)) {
            ++mStep;
            mCounter.start(0.1f, 10);
        }
        return true;
    }
    return mCounter.advance();
}
