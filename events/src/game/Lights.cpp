// The lights of the level that stand at a place. All names are guesses.
#include "game/Lights.h"

// 0x07db8e0 _ZN11PointLights8IteratorC1EPS_
PointLights::Iterator::Iterator(PointLights* lights) : mLights(lights), mLight(lights->mLights.begin()), mIndex(0) {
    while (mLight != mLights->mLights.end() && mLight->mId == cNone) ++mLight;
}
