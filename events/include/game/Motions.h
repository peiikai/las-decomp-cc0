#pragma once
#include <cmath>
#include <memory>
#include "game/StateMachine.h"
#include "game/World.h"

// Shared motions of enemies and characters. All names are guesses.
struct Motion;  // an animation

class MotionPlayer {
public:
    virtual void _v00();
    virtual void _v08();
    virtual void _v10();
    virtual void _v18();
    virtual void _v20();
    virtual void _v28();
    virtual void _v30();
    virtual void _v38();
    virtual void _v40();
    virtual void _v48();
    virtual void _v50();
    virtual void _v58();
    virtual void _v60();
    virtual void _v68();
    virtual void _v70();
    virtual void _v78();
    virtual void _v80();
    virtual void play(std::shared_ptr<Motion> motion, float blend, float start);  // 0x88
    virtual void _v90();
    virtual void _v98();
    virtual bool isLooping();  // 0xa0
    virtual void _va8();
    virtual void _vb0();
    virtual bool isDone(bool looping);  // 0xb8
    virtual void _vc0();
    virtual float getRatio();  // 0xc8
};

// Start, a loop and an end, for example of an attack that is held.
class LoopMotion {
public:
    enum State { WAIT, START, LOOP, END };

    virtual ~LoopMotion();
    void setUp(std::shared_ptr<MotionPlayer> player);
    void stopLoop(float blend);
    void startLoop();

    void beginWait(unsigned char previous);
    void updateWait();
    void beginStart(unsigned char previous);
    void updateStart();
    void beginLoop(unsigned char previous);
    void updateLoop();
    void beginEnd(unsigned char previous);
    void updateEnd();

    State toEnd() {
        if (mMotions[2]) return END;
        mIsActive = false;
        return WAIT;
    }
    void change(State next) { mStates.change(next); }
    State toLoop() { return mMotions[1] ? LOOP : toEnd(); }

    void* _08;
    StateMachine<LoopMotion, 4> mStates;    // 0x010
    std::shared_ptr<MotionPlayer> mPlayer;  // 0x150
    std::shared_ptr<Motion> mMotions[3];    // 0x160, start, loop, end
    bool mIsActive;                         // 0x190
    float mBlend;                           // 0x194
    bool mIsSetUp;                          // 0x198
};

// Height of a hop as a half sine.
class Hop {
public:
    void update(float rate);  // 0x7c5d80
    void start(float frames, const float& height) {
        mIsFalling = true;
        mHeight = height;
        mFrames = frames;
        float duration = frames / gFramesPerSecond;
        mTime = 0.0f;
        mDuration = duration;
        mIsActive = true;
        mStep = 0.0f;
    }

    void startFalling(float frames, float height) {
        mIsFalling = true;
        mHeight = height;
        mFrames = frames;
        mTime = frames * 0.5f / gFramesPerSecond;
        mDuration = frames / gFramesPerSecond;
        mIsActive = true;
        mStep = 0.0f;
    }
    static float blend(float from, float to, float part) { return from * (1.0f - part) + to * part; }
    // The half sine, going up and going down.
    static float rise(float part, float from, float to) { return blend(from, to, std::sin(part * 1.5707964f)); }
    static float fall(float part, float from, float to) { return blend(from, to, 1.0f - std::cos(part * 1.5707964f)); }

    bool mIsActive;   // 0x00
    float mStep;      // 0x04, change of the height in this frame
    float mFrames;    // 0x08
    float mHeight;    // 0x0c
    float mTime;      // 0x10
    float mDuration;  // 0x14
    bool mIsFalling;  // 0x18
};

// A jump in five steps: sign, start, rise, fall, landing.
class JumpMotion {
public:
    enum State { SIGN, START, RISE, FALL, LANDING, NONE };

    virtual ~JumpMotion();
    void setUp(std::shared_ptr<MotionPlayer> player, std::shared_ptr<Motion> sign, std::shared_ptr<Motion> start,
               std::shared_ptr<Motion> rise, std::shared_ptr<Motion> fall, std::shared_ptr<Motion> landing);
    bool update();

    void beginSign(unsigned char previous);
    void updateSign();
    void beginStart(unsigned char previous);
    void updateStart();
    void beginRise(unsigned char previous);
    void updateRise();
    void beginFall(unsigned char previous);
    void updateFall();
    void beginLanding(unsigned char previous);
    void updateLanding();

    bool play(State motion, float blend) {
        if (!mMotions[motion]) {
            mPlaying = NONE;
            return false;
        }
        mPlayer->play(mMotions[motion], blend, 0.0f);
        mPlaying = motion;
        return true;
    }
    bool isMotionDone() {
        if (mPlaying == NONE) return true;
        bool isLooping = mPlayer->isLooping();
        return mPlayer->isDone(isLooping);
    }
    void leaveGround() {
        if (!mHop.mIsActive) mHop.start(mHopFrames, mHopHeight);
        mSpeed = mJumpSpeed;
    }

    void* _08;
    StateMachine<JumpMotion, 5> mStates;    // 0x010
    std::shared_ptr<Motion> mMotions[5];    // 0x180
    std::shared_ptr<MotionPlayer> mPlayer;  // 0x1d0
    unsigned char mPlaying;                 // 0x1e0, one of State
    float mSignFrames;                      // 0x1e4
    float mHopFrames;                       // 0x1e8
    float mHopHeight;                       // 0x1ec
    float mJumpSpeed;                       // 0x1f0
    float mRate;                            // 0x1f4
    float mStartRatio;                      // 0x1f8, part of the start motion after which the hop begins
    float mBlend[6];                        // 0x1fc, the last one from the start to the fall
    bool mIsActive;                         // 0x214
    bool mIsLanded;                         // 0x215
    float mSpeed;                           // 0x218
    float mSignLeft;                        // 0x21c
    bool mIsSigning;                        // 0x220
    Hop mHop;                               // 0x224
};
