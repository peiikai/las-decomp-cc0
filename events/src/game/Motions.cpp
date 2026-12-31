// Motions in several steps that enemies and characters share. Names are guesses.
#include "game/Motions.h"
#include <cmath>

// 0x07c2f30 _ZN10LoopMotion5setUpENSt3__110shared_ptrI12MotionPlayerEE
void LoopMotion::setUp(std::shared_ptr<MotionPlayer> player) {
    mPlayer = player;
    mStates.setOwner(this);
    mStates.set(WAIT, "Wait", nullptr, &LoopMotion::updateWait, nullptr);
    mStates.set(START, "Start", &LoopMotion::beginStart, &LoopMotion::updateStart, nullptr);
    mStates.set(LOOP, "Loop", &LoopMotion::beginLoop, &LoopMotion::updateLoop, nullptr);
    mStates.set(END, "End", &LoopMotion::beginEnd, &LoopMotion::updateEnd, nullptr);
    if (mIsSetUp) {
        mIsActive = false;
        mStates.change(WAIT);
    }
    mIsSetUp = true;
}

// 0x07c3060 _ZN10LoopMotion10updateWaitEv
void LoopMotion::updateWait() {}

// 0x07c3070 _ZN10LoopMotion10beginStartEh
void LoopMotion::beginStart(unsigned char) {
    mPlayer->play(mMotions[0], mBlend, 0.0f);
}

// 0x07c3160 _ZN10LoopMotion11updateStartEv
void LoopMotion::updateStart() {
    if (!mPlayer->isDone(false) || !mIsSetUp) return;
    State next = toLoop();
    mStates.change(next);
}

// 0x07c31e0 _ZN10LoopMotion9beginLoopEh
void LoopMotion::beginLoop(unsigned char previous) {
    float blend = previous == START ? 0.0f : mBlend;
    mPlayer->play(mMotions[1], blend, 0.0f);
}

// 0x07c32e0 _ZN10LoopMotion10updateLoopEv
void LoopMotion::updateLoop() {}

// 0x07c32f0 _ZN10LoopMotion8beginEndEh
void LoopMotion::beginEnd(unsigned char) {
    mPlayer->play(mMotions[2], mBlend, 0.0f);
}

// 0x07c33e0 _ZN10LoopMotion9updateEndEv
void LoopMotion::updateEnd() {
    if (!mPlayer->isDone(false) || !mIsSetUp) return;
    mIsActive = false;
    mStates.change(WAIT);
}

// 0x07c3780 _ZN10LoopMotion9startLoopEv
void LoopMotion::startLoop() {
    if (!mIsActive || !mIsSetUp || mStates.mCurrent != START) return;
    mBlend = 0.166667f;
    change(toLoop());
}

// 0x07c37f0 _ZN10LoopMotion8stopLoopEf
void LoopMotion::stopLoop(float blend) {
    if (!mIsActive || !mIsSetUp || mStates.mCurrent != LOOP) return;
    mBlend = blend;
    change(toEnd());
}

// 0x07c3910 _ZN10JumpMotion5setUpENSt3__110shared_ptrI12MotionPlayerEENS1_I6MotionEES5_S5_S5_S5_
void JumpMotion::setUp(std::shared_ptr<MotionPlayer> player, std::shared_ptr<Motion> sign,
                       std::shared_ptr<Motion> start, std::shared_ptr<Motion> rise, std::shared_ptr<Motion> fall,
                       std::shared_ptr<Motion> landing) {
    mPlayer = player;
    mMotions[SIGN] = sign;
    mMotions[START] = start;
    mMotions[RISE] = rise;
    mMotions[FALL] = fall;
    mMotions[LANDING] = landing;
    mStates.setOwner(this);
    mStates.set(SIGN, "Sign", &JumpMotion::beginSign, &JumpMotion::updateSign, nullptr);
    mStates.set(START, "Start", &JumpMotion::beginStart, &JumpMotion::updateStart, nullptr);
    mStates.set(RISE, "Rise", &JumpMotion::beginRise, &JumpMotion::updateRise, nullptr);
    mStates.set(FALL, "Fall", &JumpMotion::beginFall, &JumpMotion::updateFall, nullptr);
    mStates.set(LANDING, "Landing", &JumpMotion::beginLanding, &JumpMotion::updateLanding, nullptr);
}

// 0x07c3c70 _ZN10JumpMotion9beginSignEh
void JumpMotion::beginSign(unsigned char) {
    mSignLeft = mSignFrames * (1.0f / 60.0f);
    mIsSigning = true;
    mSpeed = 0.0f;
    play(SIGN, mBlend[SIGN]);
}

// 0x07c3d90 _ZN10JumpMotion10updateSignEv
void JumpMotion::updateSign() {
    if (mSignLeft <= 0.0f) mStates.change(START);
    if (!mIsSigning) return;
    float rate = mRate <= 0.0f ? 1.0f : mRate;
    float left = mSignLeft - rate * gSecondsPerFrame;
    mSignLeft = left < 0.0f ? 0.0f : left;
}

// 0x07c3e10 _ZN10JumpMotion10beginStartEh
void JumpMotion::beginStart(unsigned char) {
    play(START, mBlend[START]);
}

// 0x07c3f10 _ZN10JumpMotion11updateStartEv
void JumpMotion::updateStart() {
    if (mStartRatio > 0.0f && mPlayer->getRatio() >= mStartRatio) leaveGround();
    if (isMotionDone()) mStates.change(RISE);
}

// 0x07c3ff0 _ZN10JumpMotion9beginRiseEh
void JumpMotion::beginRise(unsigned char) {
    leaveGround();
    play(RISE, mBlend[RISE]);
}

// 0x07c4130 _ZN10JumpMotion10updateRiseEv
void JumpMotion::updateRise() {
    if (mHop.mIsActive && mHop.mTime < mHop.mDuration * 0.5f) return;
    mStates.change(FALL);
}

// 0x07c4160 _ZN10JumpMotion9beginFallEh
void JumpMotion::beginFall(unsigned char previous) {
    mSpeed = mJumpSpeed;
    mHop.mIsFalling = true;
    mIsLanded = false;
    if (!mHop.mIsActive) mHop.startFalling(mHopFrames, mHopHeight);
    if (!play(FALL, mBlend[FALL]) && previous != RISE) play(RISE, mBlend[5]);
}

// 0x07c4380 _ZN10JumpMotion10updateFallEv
void JumpMotion::updateFall() {
    if (mIsLanded) mStates.change(LANDING);
}

// 0x07c43a0 _ZN10JumpMotion12beginLandingEh
void JumpMotion::beginLanding(unsigned char) {
    mHop.mIsFalling = false;
    mSpeed = 0.0f;
    play(LANDING, mBlend[LANDING]);
}

// 0x07c44a0 _ZN10JumpMotion13updateLandingEv
void JumpMotion::updateLanding() {
    if (isMotionDone()) mIsActive = false;
}

// 0x07c4680 _ZN10JumpMotion6updateEv
bool JumpMotion::update() {
    mStates.update();
    mHop.update(mRate);
    return mIsActive;
}

// 0x07c5d80 _ZN3Hop6updateEf
void Hop::update(float rate) {
    if (!mIsActive) return;
    if (mTime >= mDuration) {
        mIsActive = false;
        return;
    }
    float half = mDuration * 0.5f;
    float time = mTime + gSecondsPerFrame * rate;
    if (time <= half) {
        float before = rise(mTime / half, 0.0f, mHeight);
        mStep = rise(time / half, 0.0f, mHeight) - before;
    } else if (mTime < mDuration) {
        float before = mTime - half;
        float past = time - half;
        float length = mDuration - half;
        before = fall(before / length, mHeight, 0.0f);
        mStep = fall(past / length, mHeight, 0.0f) - before;
    }
    mTime = time;
}
