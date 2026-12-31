// The named camera presets. All names are guesses.
#include "game/World.h"
#include "util/StringView.h"

// What a preset sets.
struct CameraPreset {
    float mRoll;       // 0x00
    float mAngle;      // 0x04
    float mNear;       // 0x08
    float mFar;        // 0x0c
    float mDistanceX;  // 0x10
    float mDistanceY;  // 0x14
    float mPitch;      // 0x18
};

enum { cPresetCount = 0x21 };
extern const CameraPreset* const cPresets[cPresetCount];  // 0x1b5a960

// 0x00c8ca0 _ZN13CameraPresets5applyEPKcmf
void CameraPresets::apply(const char* name, size_t length, float chaseRatio) {
    int index = find(name, length);
    if (index < 0) return;
    const CameraPreset* preset = cPresets[uint8_t(index)];
    mPreset = index;
    mChaseRatio = chaseRatio;
    mLastPreset = index;
    mAngle = preset->mAngle;
    mNear = preset->mNear;
    mFar = preset->mFar;
    mDistanceX = preset->mDistanceX;
    mDistanceY = preset->mDistanceY;
    mRoll = preset->mRoll;
    mPitch = preset->mPitch;
}
