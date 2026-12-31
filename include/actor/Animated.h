// Actors that play one of their animations. The names are guesses; the offsets are those of the game.
#pragma once
#include "actor/std.h"

struct Animation;
struct AnimationPlayer {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void play(std::shared_ptr<Animation> animation, float blendTime, float start);       // 0x88
};

namespace per {
// The parameters are the offsets of the player and of the animation in the class.
template <int PlayerAt, int AnimationAt, bool = (PlayerAt < AnimationAt)> struct Members {
    char _0[PlayerAt];
    AnimationPlayer* mPlayer;
    char _a[AnimationAt - PlayerAt - 8];
    std::shared_ptr<Animation> mAnimation;
};
template <int PlayerAt, int AnimationAt> struct Members<PlayerAt, AnimationAt, false> {
    char _0[AnimationAt];
    std::shared_ptr<Animation> mAnimation;
    char _a[PlayerAt - AnimationAt - 0x10];
    AnimationPlayer* mPlayer;
};
template <int PlayerAt, int AnimationAt> struct Animated : Members<PlayerAt, AnimationAt> {
    void play(float blendTime) { this->mPlayer->play(this->mAnimation, blendTime, 0.0f); }
};

// An actor with an animation for each of its moods, one of which is the current one.
template <int AnimationsAt, int PlayerAt, int CurrentAt, bool = (PlayerAt < CurrentAt)> struct Moods {
    char _0[AnimationsAt];
    std::shared_ptr<Animation> mAnimations[(PlayerAt - AnimationsAt) / 16];
    char _a[PlayerAt - AnimationsAt - (PlayerAt - AnimationsAt) / 16 * 16];
    AnimationPlayer* mPlayer;
    char _b[CurrentAt - PlayerAt - 8];
    unsigned char mCurrent;
};
template <int AnimationsAt, int PlayerAt, int CurrentAt> struct Moods<AnimationsAt, PlayerAt, CurrentAt, false> {
    char _0[AnimationsAt];
    std::shared_ptr<Animation> mAnimations[(CurrentAt - AnimationsAt) / 16];
    unsigned char mCurrent;
    char _a[PlayerAt - CurrentAt - 1];
    AnimationPlayer* mPlayer;
};
template <int AnimationsAt, int PlayerAt, int CurrentAt> struct Moody : Moods<AnimationsAt, PlayerAt, CurrentAt> {
    void play(unsigned char mood, float blendTime) {
        std::shared_ptr<Animation> animation = this->mAnimations[mood];
        if (!animation) return;
        this->mPlayer->play(animation, blendTime, 0.0f);
        this->mCurrent = mood;
    }
};
}
