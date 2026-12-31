// Plays an actor's animation as a clip of a timeline. All names are guesses, except the parameter's.
#include "event/FlowRunner.h"
#include "game/World.h"

namespace event {

inline float clamp(float value, float low, float high) {
    float result = low;
    if (!(value < low)) {
        result = value;
        if (high < value) result = high;
    }
    return result;
}

// One running animation.
struct PlayingAnimation {
    virtual void _0();
    virtual void _1();
    virtual void _2();
    virtual void _3();
    virtual void _4();
    virtual void _5();
    virtual void _6();
    virtual void _7();
    virtual void _8();
    virtual void setTime(float seconds);  // 0x48
    virtual float _a();
    virtual float length();               // 0x58
    virtual void setSpeed(float speed);   // 0x60
};

// Has a slot for each animation that can run at the same time.
struct Animator {
    PlayingAnimation* slot(int index) const { return index >= 0 && index < mCount ? mSlots[index] : nullptr; }
    float length(int index) const {
        if (PlayingAnimation* animation = slot(index)) return animation->length();
        return 0.0f;
    }
    void setTime(int index, float seconds) {
        float time = clamp(seconds, 0.0f, length(index));
        if (PlayingAnimation* animation = slot(index)) animation->setTime(time);
    }

    char _00[0x40];
    unsigned mFlags;  // 0x40
    char _44[0x5c];
    PlayingAnimation** mSlots;  // 0xa0
    char _a8[0x10];
    int mCount;  // 0xb8
};

struct AnimatedModel {
    struct Layers {
        int count() const { return (mBase != 0) + (mExtra != 0) + mOthers; }
        char _00[0x18];
        int mBase;  // 0x18
        char _1c[0xc];
        int mExtra;  // 0x28
        char _2c[0xc];
        int mOthers;  // 0x38
    };
    char _00[0x40];
    unsigned mFlags;  // 0x40
    char _44[0xac];
    Layers* mLayers;  // 0xf0
};

class AnimatedActor {
public:
    ActionResult play(const ore::StringView& name, int slot);  // 0x0af1040
    void playClip(const ActionArg& arg);
    std::shared_ptr<const AnimatedModel> model() const { return mModel; }

    char _000[0x198];
    std::shared_ptr<AnimatedModel> mModel;  // 0x198
    char _1a8[0x10];
    std::shared_ptr<Animator> mAnimator;    // 0x1b8
};

// 0x0af22e0 _ZN5event13AnimatedActor8playClipERKNS_9ActionArgE
// 0x0af30d0 _ZZN5event13AnimatedActor8playClipERKNS_9ActionArgEENK3$_0clEv
// 0x0af2d00 _ZZN5event13AnimatedActor8playClipERKNS_9ActionArgEENK3$_1clEf
// 0x0af29d0 _ZZN5event13AnimatedActor8playClipERKNS_9ActionArgEENK3$_2clEv
void AnimatedActor::playClip(const ActionArg& arg) {
    ore::StringView name = arg.params().getString("name");
    int slot = isAlive(mModel) ? model()->mLayers->count() : 0;
    std::shared_ptr<Animator> animator = mAnimator;
    if (!isAlive<const Animator>(animator)) return;
    runClip(
        arg.runner(), arg,
        [this, animator, name, slot] {
            play(name, 1);
            if (PlayingAnimation* animation = animator->slot(slot)) animation->setSpeed(0.0f);
        },
        [animator, slot](float seconds) {
            if (!isAlive<const Animator>(animator)) return;
            animator->setTime(slot, seconds);
        },
        [animator, slot] {
            if (!isAlive<const Animator>(animator)) return;
            if (PlayingAnimation* animation = animator->slot(slot)) animation->setSpeed(1.0f);
        });
}

}  // namespace event
