// Making all lights of the level darker while an event runs. Names are guesses.
#include "game/Lights.h"
#include "game/World.h"

// NON_MATCHING 0x07db5f0 _ZN13StashedValues13saveIntensityEfj: 183 words, the game reads the iterator again after each insert
// NON_MATCHING 0x07dbb90 _ZNSt3__112__hash_tableINS_17__hash_value_typeIjfEENS_22__unordered_map_hasherIjS2_NS_4hashIjEELb1EEENS_21__unordered_map_equalIjS2_NS_8equal_toIjEELb1EEENS_9allocatorIS2_EEE20__node_insert_uniqueEPNS_11__hash_nodeIS2_PvEE: 109 words, rows
void StashedValues::saveIntensity(float attenuation, unsigned frames) {
    std::shared_ptr<LightManager> manager = World::instance().mLights;
    PointLights& lights = manager->mScene->mLights;
    mIntensities.clear();
    for (PointLights::Iterator it(&lights); !it.isAtEnd(); it.next()) {
        PointLight& light = *it;
        float part = light.mIntensity / light.mFullIntensity;
        mIntensities.insert(std::make_pair(light.mId, part));
    }
    if (mIntensities.empty()) return;
    mIntensityGoal = attenuation;
    mFrames = frames;
    mFrame = frames;
    mFramesLeft = 0;
    mDirection = -1;
    if (uint8_t(frames) == 0) updateIntensity();
}

// NON_MATCHING 0x07dbd70 _ZN13StashedValues15updateIntensityEv: 70 words, order of the last blocks
void StashedValues::updateIntensity() {
    mFrame += mDirection;
    if (mFrames == 0) {
        mFrames = 1;
        mFrame = mFramesLeft = mDirection >= 0;
    }
    float ratio = float(mFrame) / mFrames;
    float part = mIntensityGoal + ratio * (1.0f - mIntensityGoal);
    std::shared_ptr<LightManager> manager = World::instance().mLights;
    PointLights& lights = manager->mScene->mLights;
    for (auto& entry : mIntensities) {
        PointLight* light = lights.find(entry.first);
        if (light) light->setPart(entry.second * part);
    }
    if (mFrame == mFramesLeft && mDirection > 0) mIntensities.clear();
}
