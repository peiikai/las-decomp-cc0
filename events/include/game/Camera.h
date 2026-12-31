#pragma once
#include <memory>
#include "game/SceneObject.h"
#include "game/World.h"
#include "nn/Vector3f.h"

// Placeholder names: the camera and what events do with it.

// One kind of shaking.
struct ShakeParam {
    ShakeParam() : mSpeed(7.0f, 7.0f, 7.0f), mScale(nn::util::Vector3f::ConstantOne), mChange(0.25f, 0.25f, 0.25f) { mStrength = 0; }
    void clear() {
        mStrength = 0;
        mSpeed = nn::util::Vector3f(7.0f, 7.0f, 7.0f);
        mScale = nn::util::Vector3f::ConstantOne;
        mChange = nn::util::Vector3f(0.25f, 0.25f, 0.25f);
    }
    explicit ShakeParam(uint8_t power);  // 0x07f8580, 0 to 3

    float mStrength;             // 0x00
    nn::util::Vector3f mSpeed;   // 0x10
    nn::util::Vector3f mScale;   // 0x20
    nn::util::Vector3f mChange;  // 0x30
};

class CameraShake : public SceneObject {
public:
    // Goes from one kind to another within some seconds.
    void start(const ShakeParam& from, const ShakeParam& to, float duration) {
        mFrom = from;
        mTo = to;
        mCurrent = from;
        mTime = 0;
        mDuration = duration;
    }
    void start(const ShakeParam& param, float duration) {
        ShakeParam end = param;
        end.mStrength = 0;
        start(param, end, duration);
    }

    void stop() {
        mFrom.clear();
        mTo.clear();
        mCurrent.clear();
        mTime = 0;
        mDuration = 0;
    }

    char _0b0[0xa0];
    ShakeParam mFrom;     // 0x150
    ShakeParam mTo;       // 0x190
    ShakeParam mCurrent;  // 0x1d0
    float mTime;          // 0x210
    float mDuration;      // 0x214
};

class CameraObject : public SceneObject {
public:
    std::shared_ptr<class CameraBlendTask> blend(float seconds, StashedValues& depthOfField);  // 0x07e06e0, the result's type is a guess
    std::shared_ptr<class CameraBlendTask> blend(float seconds, const struct CameraParams& params);      // 0x07e06e0
    std::shared_ptr<class CameraBlendTask> blendTo(float chaseRatio, const CameraParams& params);            // 0x00c7540, a guess
    std::shared_ptr<class CameraBlendTask> lookAt(const nn::util::Vector3f& position, float chaseRatio, float distanceOffset);  // 0x07ddb00, a guess
    void enable() noexcept {
        bool wasActive = isActive();
        mFlags |= 1;
        if (wasActive != isActive()) activeChanged();
    }

    void disable() noexcept {
        bool wasActive = isActive();
        mFlags &= ~1;
        if (wasActive != isActive()) activeChanged();
    }

    char _0b0[0x1f8];
    std::shared_ptr<CameraShake> mShake;  // 0x2a8
    std::shared_ptr<SceneCamera> camera() const { return mCamera; }
    std::shared_ptr<SceneCamera> mCamera; // 0x2b8, the one that it follows or starts from, a guess
    char _2c8[0x258];
    float mChaseRatio;                    // 0x520
};

// Waits for some seconds.
class TimeTask final : public virtual event::UpdateTask, public virtual event::ActionTask {
public:
    explicit TimeTask(float seconds) : mSecondsLeft(seconds), mIsSkipped(false) {}
    engine::SignalBase<void()>::State& ended() override { return mDone.mState; }
    bool isDone() override { return !mDone.isUsed(); }
    void update() override {
        if (isDone()) return;
        mSecondsLeft -= gSecondsPerFrame;
        if (mSecondsLeft <= 0.0f) {
            mSecondsLeft = 0;
            engine::Signal<void()>& done = mDone;
            done.emit();
        }
    }
    void skip() override {
        if (isDone() || isSkipped()) return;
        mIsSkipped = true;
        mSecondsLeft = 0;
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    EndSignal mDone;     // 0x08
    float mSecondsLeft;  // 0x60
    bool mIsSkipped;     // 0x64
};
