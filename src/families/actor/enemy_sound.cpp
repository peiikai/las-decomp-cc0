// The sound that goes with the event of a boss: played by one of the enemy's parts, with a function for its end.
// Every class with a boss event has its own copy. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Event.h"

namespace per {
struct Finished;                                 // what the function gets, not known; a type of its own keeps its profile counts apart
typedef std::function<void(Finished&)> OnEnd;
struct Stopped;                                  // what the player passes; another type than Finished, as its functions have other counts
typedef std::function<void(Stopped&)> OnStop;
struct EndPlayer { virtual ~EndPlayer(); virtual void v2(); virtual void v3(); virtual int start(const OnStop& f); };   // SoundPlayer of Event.h
struct Speaker : Kind<Speaker, Actor> {          // the owner of a part, as far as it is used here
    char _de[0x2b8 - 0xde];
    EndPlayer* mPlayer;                            // 0x2b8
};
struct Locked { explicit Locked(const Part& part); std::shared_ptr<Speaker> mOwner; };       // 0x06f390, matched in actor/lock.cpp

// In most classes nobody uses the result of startSound and the linker removes it. In one class (1) somebody does.
template <int Class> struct SoundEvent : Event {
    void stopSound();                            // 0x0162760, matched in lib/small.cpp
    bool startSound(const std::shared_ptr<Speaker>& owner, OnEnd onEnd);
    void playSound(const std::shared_ptr<Speaker>& owner, const OnEnd& onEnd);
    void playSound(const OnEnd& onEnd);
    bool tryPlaySound(const OnEnd& onEnd);
};
struct SoundEnd {                                // a lambda in the game
    Event* mEvent;
    OnEnd mCallback;
    bool mIsLast;
    void operator()(Stopped&) const;
};

inline int startFor(const std::shared_ptr<Speaker>& owner, const OnStop& f) { return owner->mPlayer->start(f); }

template <int Class> bool SoundEvent<Class>::startSound(const std::shared_ptr<Speaker>& owner, OnEnd onEnd) {
    _d8 = startFor(owner, SoundEnd{this, onEnd, true});
    if (!_d8) return false;
    _e0 = owner;
    return true;
}

template <int Class> __attribute__((used)) void SoundEvent<Class>::playSound(const std::shared_ptr<Speaker>& owner, const OnEnd& onEnd) {
    if (!isActorAlive()) return;
    if (_d8) stopSound();
    if (isAlive(owner)) startSound(owner, onEnd);
}

template <int Class> __attribute__((used)) void SoundEvent<Class>::playSound(const OnEnd& onEnd) {
    if (!isActorAlive()) return;
    if (_d8) stopSound();
    for (size_t i = 0; mActor->mParts.size() > i; i++) {
        Locked locked(*mActor->part(i));
        if (isAlive(locked.mOwner)) {
            startSound(locked.mOwner, onEnd);
            return;
        }
    }
}
// The same, but it says whether a sound is playing now (only in some classes).
template <int Class> __attribute__((used)) bool SoundEvent<Class>::tryPlaySound(const OnEnd& onEnd) {
    if (!isActorAlive()) return false;
    if (_d8) stopSound();
    for (size_t i = 0; mActor->mParts.size() > i; i++) {
        Locked locked(*mActor->part(i));
        if (isAlive(locked.mOwner)) {
            startSound(locked.mOwner, onEnd);
            break;
        }
    }
    return _d8 != 0;
}
template struct SoundEvent<1>;
template struct SoundEvent<2>;
__attribute__((used)) bool startSound(SoundEvent<1>& e, const std::shared_ptr<Speaker>& owner, const OnEnd& onEnd) { return e.startSound(owner, onEnd); }
}
// family 0x0162f00 _ZN3per10SoundEventILi1EE10startSoundERKNSt3__110shared_ptrINS_7SpeakerEEENS2_8functionIFvRNS_8FinishedEEEE
// family 0x0162af0 _ZN3per10SoundEventILi1EE9playSoundERKNSt3__110shared_ptrINS_7SpeakerEEERKNS2_8functionIFvRNS_8FinishedEEEE
// family 0x0162c70 _ZN3per10SoundEventILi1EE9playSoundERKNSt3__18functionIFvRNS_8FinishedEEEE
// family 0x0190200 _ZN3per10SoundEventILi2EE10startSoundERKNSt3__110shared_ptrINS_7SpeakerEEENS2_8functionIFvRNS_8FinishedEEEE
// family 0x018f5f0 _ZN3per10SoundEventILi2EE9playSoundERKNSt3__18functionIFvRNS_8FinishedEEEE
// family 0x01630c0 _ZNSt3__18functionIFvRN3per7StoppedEEEC2INS1_8SoundEndEvEET_
// family 0x01fd5a0 _ZN3per10SoundEventILi2EE12tryPlaySoundERKNSt3__18functionIFvRNS_8FinishedEEEE
