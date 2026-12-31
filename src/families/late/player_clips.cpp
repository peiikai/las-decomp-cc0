// Something the player holds or rides plays a clip of its own together with him. Names are guesses, the texts are from the game.
#include "actor/std.h"
#include "actor/World.h"
#include "util/StringView.h"
#define KEEP __attribute__((used))
struct Animations {                                                 // the part of an actor that plays its clips
    void play(const ore::StringView& layer, const ore::StringView& clip);     // 0x10d4ee0
    void queue(const ore::StringView& layer, const ore::StringView& clip);    // 0x10d4410
    void restart(const char* layer, const ore::StringView& clip);        // 0x10d3850
};
struct Held : per::Middle {
    void play(const ore::StringView& clip) { if (mAnimations) mAnimations->play("Other", clip); }
    void playAgain(const ore::StringView& clip) {
        if (!mAnimations) return;
        mAnimations->play("Other", clip);
        mAnimations->queue("Other", clip);
        if (mAnimations) mAnimations->restart("Other", clip);
    }
    char _44[0x58 - 0x44];
    Animations* mAnimations;                                        // 0x58
};

inline bool isAlive(std::shared_ptr<Held> p) { return p && !(p->mFlags & Object::cDead); }
struct Holder {
    template <class C> KEEP void play() { if (isAlive(mHeld)) mHeld->play(C::name()); }
    template <class C> KEEP void playAgain() { if (isAlive(mHeld)) mHeld->playAgain(C::name()); }
    char _0[0x2b8];
    std::shared_ptr<Held> mHeld;                                    // 0x2b8
};
#define CLIP(name_) struct name_ { static ore::StringView name() { return #name_; } };
CLIP(Move) CLIP(Hit) CLIP(Hit_Light) CLIP(Vanish) CLIP(Burn) CLIP(Hit_Water_Light) CLIP(Disappear)
template void Holder::play<Move>(); template void Holder::play<Hit>(); template void Holder::play<Hit_Light>();
template void Holder::play<Vanish>(); template void Holder::play<Burn>(); template void Holder::play<Hit_Water_Light>();
template void Holder::playAgain<Burn>(); template void Holder::playAgain<Vanish>(); template void Holder::playAgain<Move>();
template void Holder::playAgain<Disappear>(); template void Holder::playAgain<Hit>();
// family 0x0d85060 _ZN6Holder4playI4MoveEEvv
// family 0x0d853e0 _ZN6Holder4playI3HitEEvv
// family 0x0d854d0 _ZN6Holder4playI9Hit_LightEEvv
// family 0x0d855c0 _ZN6Holder4playI6VanishEEvv
// family 0x0d856b0 _ZN6Holder4playI4BurnEEvv
// family 0x0d86a90 _ZN6Holder4playI15Hit_Water_LightEEvv
// family 0x0d852d0 _ZN6Holder9playAgainI4BurnEEvv
// family 0x0d857a0 _ZN6Holder9playAgainI6VanishEEvv
// family 0x0d858b0 _ZN6Holder9playAgainI4MoveEEvv
// family 0x0d8a700 _ZN6Holder9playAgainI9DisappearEEvv
// family 0x0d8a810 _ZN6Holder9playAgainI3HitEEvv
