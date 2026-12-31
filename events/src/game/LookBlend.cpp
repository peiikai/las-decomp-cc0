// The camera goes from the target it looks at to the next one. Names are guesses.
#include <memory>

class LookTarget;

class LookBlend {
public:
    void goOn();  // 0x07dc510

    char _00[0xc1];
    bool mIsActive;                      // 0xc1
    std::weak_ptr<LookTarget> mTarget;   // 0xc8
    float mStep;                         // 0xd8, one frame as a part of all
    int mFrame;                          // 0xdc
    int mFrames;                         // 0xe0
    char _e4[0xc];
    int mNextFrames;                     // 0xf0
    std::weak_ptr<LookTarget> mNext;     // 0xf8
};

// 0x07dc510 _ZN9LookBlend4goOnEv
void LookBlend::goOn() {
    std::shared_ptr<LookTarget> target = mTarget.lock();
    std::shared_ptr<LookTarget> next = mNext.lock();
    if (next && target != next) {
        mTarget = mNext;
        mNext.reset();
        mFrames = mNextFrames;
        mStep = mFrames == 0 ? 0.0f : 1.0f / mFrames;
        mFrame = 0;
        mIsActive = true;
    } else {
        mTarget.reset();
        mNext.reset();
        mIsActive = false;
    }
}
