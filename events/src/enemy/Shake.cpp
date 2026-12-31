// Shaking of enemies that are hit or about to burst.
#include "enemy/Shake.h"
#include "game/AudioSystem.h"
#include "nn/SinCos.h"

void playSound(const ore::StringView& label, const nn::util::Vector3f& position, void* _2, float volume, float pitch);  // 0x0a5c70

// 0x07c62b0 _ZN5Shake5startERKN2nn4util8Vector3fE
void Shake::start(const nn::util::Vector3f& position) {
    mAngle = 0;
    mSwing = mFirstSwing;
    AudioSystem::instance();
    playSound("SE_ENE_ALL_STUN_END", position, nullptr, 1.0f, 1.0f);
}

// NON_MATCHING 0x07c6380 _ZN5Shake4moveEPKNSt3__110unique_ptrINS_4PartENS0_14default_deleteIS2_EEEES7_RKN2nn4util8Vector3fE: 57 words
void Shake::move(const std::unique_ptr<Part>* begin, const std::unique_ptr<Part>* end, const nn::util::Vector3f& offset) {
    for (; begin != end; ++begin) {
        std::shared_ptr<Transform> node = (*begin)->mNode.lock();
        if (!node) continue;
        node->mPosition.mValue = (*begin)->mRest.mValue + offset.mValue;
        node->markDirty();
    }
}

// Moves the value towards the target by one step. True when it is there.
static inline bool approach(float* value, float target, float step) {
    float rest = target - *value;
    if (rest > step) {
        *value += step;
        return false;
    }
    if (rest < -step) {
        *value -= step;
        return false;
    }
    *value = target;
    return true;
}

// 0x07c6490 _ZN5Shake6updateEv
bool Shake::update() {
    if (approach(&mSwing, 0.0f, mDecrease)) return true;
    nn::util::Vector3f offset(mSwing * nn::util::SinTable(mAngle), 0.0f, 0.0f);
    move(mParts.data(), mParts.data() + mParts.size(), offset);
    mAngle += 0x2aaaaaaa;
    return false;
}
