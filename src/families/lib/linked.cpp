// build: lto types.cpp
// A part that is linked to an actor and does nothing once that actor is gone.
#include "lib/actor.h"
#include "lib/states.h"
#include <unordered_map>
#include <vector>

#define KEEP __attribute__((used))

// Creates its object on first use and deletes it with a function that is stored next to it.
template <class T> struct Singleton {
    static T& instance() {
        if (!T::sInstance) {
            T::sInstance.reset(new T);
            T::sInstance.get_deleter() = T::destroy;
        }
        return *T::sInstance;
    }
};
struct PlayerActor : Actor {};                   // guess: a class of its own, its pointer has other counts than that of Actor (0x15d730)
// Knows the player (guess: every group number is compared with this actor's).
struct PlayerManager {
    PlayerManager();                             // 0x7370
    static void destroy(PlayerManager* p);       // 0x1bcf0
    char _0[0x4b8];
    std::shared_ptr<PlayerActor> mPlayer;              // 0x4b8
    char _4c8[0x1f8];
    static std::unique_ptr<PlayerManager, void (*)(PlayerManager*)> sInstance;       // 0x1c97188
};
inline int groupOf(const Actor& a) { return *(const int*)((const char*)&a + 0xb0); }

struct SoundPlayer { virtual ~SoundPlayer(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void stop(int handle); };
struct SoundManager {                            // guess: handles are started and stopped here
    SoundManager();                              // 0x81c100
    static void destroy(SoundManager* p);        // 0x81c430
    char _0[0x90];
    SoundPlayer* mPlayer;                        // 0x90
    char _98[0x148];
    static std::unique_ptr<SoundManager, void (*)(SoundManager*)> sInstance;         // 0x1cb24d8
};

// The parameters of an event action, read by name.
struct Text { const char* data; size_t length; Text(const char* s) : data(s), length(__builtin_strlen(s)) {} };
struct Params {
    const void* mData;
    ~Params() {}
};
// Another set of parameters; its destructor is empty but defined in another file, so the compiler learns that only at link time.
struct Values {
    const void* mData;
    ~Values();
};
int getInt(const Params& p, const Text& name);   // 0x109f860
bool getBool(const Params& p, const Text& name); // 0x109f7b0

namespace per {
// N separates the classes; the functions they call are their own.
template <int N> struct End { int _0; };
template <int N> struct Done { int _0; };
template <int N> struct Model;
template <int N> void show(Model<N>* m, int index, bool isVisible);
template <int N> bool start(Actor* a, int number, std::function<void(Done<N>&)> onDone);
template <int N, int M> struct Entry { char _0[0x50]; std::function<void(Entry&)> mCall; };      // 0x80 bytes; the first part is a short name
template <int N> struct Speaking;                // an actor with a voice (0x2b8) and an effect player (0x310)
template <int N, int M> struct Kept { int _0; };       // four different classes, not known
template <int N> struct Listener : Actor {};
template <int N> struct Partner : Actor {};      // the second object, class not known
template <int N> struct Called;                  // what the last callback gets, not known
template <int N> struct Linked {
    ~Linked();                                   // 0x171140
    std::shared_ptr<Listener<N>> mActor;         // 0x0
    char _10[0x28];
    std::shared_ptr<Partner<N>> mOther;          // 0x38
    std::function<void(End<N>&)> mOnEnd;         // 0x50
    std::vector<Entry<N, 0>> mActions;           // 0x80
    std::vector<Entry<N, 1>> mQueries;           // 0x98: which of the two is which is a guess
    std::unordered_map<size_t, std::weak_ptr<Kept<N, 0>>> mKept;     // 0xb0
    int mVoice;                                  // 0xd8
    std::weak_ptr<Speaking<N>> mVoiceActor;      // 0xe0
    int mEffect;                                 // 0xf0
    std::weak_ptr<Speaking<N>> mEffectActor;     // 0xf8
    std::vector<std::weak_ptr<Model<N>>> mGroup; // 0x108
    int mNumber;                                 // 0x120
    std::function<void(Done<N>&)> mOnDone;       // 0x130
    bool mIsStarted;                             // 0x160
    std::function<void(Called<N>&)> mOnCall;     // 0x170
    std::shared_ptr<Kept<N, 1>> mFirst;          // 0x1a0
    std::shared_ptr<Kept<N, 2>> mSecond;         // 0x1b0
    void* mData;                                 // 0x1c0
    std::shared_ptr<Kept<N, 3>> mThird;             // 0x1c8
    int mSound;                                  // 0x1d8

    bool isActorAlive() const;
    bool isOtherAlive() const;
    void setOnEnd(const std::function<void(End<N>&)>& f);
    bool isInPlayerGroup() const;
    void startNow();
    void stopVoice();                            // 0x162760
    void stopEffect();                           // 0x1628c0
    void stopSound();                            // 0x162a20
    void clear();                                // 0x162410
};
template <int N> KEEP Linked<N>::~Linked() = default;
template <int N> KEEP void Linked<N>::clear() {
    mActor = nullptr;
    mOther = nullptr;
    mKept.clear();
    for (auto& p : mGroup) p.reset();
    mGroup.clear();
    mOnEnd = nullptr;
    mActions.clear();
    mQueries.clear();
    mThird = nullptr;
    mSecond = nullptr;
    mData = nullptr;
    mFirst = nullptr;
    stopVoice();
    stopEffect();
    stopSound();
}
// Shows one of the actor's models.
template <int N> struct Shown {
    Linked<N>* mPart;                            // 0x0
    char _8[0x28];
    Model<N>* mModel;                            // 0x30
    void setVisible(const Params& p);
};
template <int N> KEEP bool Linked<N>::isActorAlive() const { return isAlive(mActor); }                           // 0x15e2a0, 0x7d0a0
template <int N> KEEP bool Linked<N>::isOtherAlive() const { return isAlive(mOther); }                           // 0x15e3a0
template <int N> KEEP void Linked<N>::setOnEnd(const std::function<void(End<N>&)>& f) { if (isActorAlive() && isOtherAlive()) mOnEnd = f; }   // 0x15d230
template <int N> KEEP bool Linked<N>::isInPlayerGroup() const {                                                  // 0x15d730
    if (!isActorAlive()) return false;
    auto player = Singleton<PlayerManager>::instance().mPlayer;
    if (player && (groupOf(*mActor) == -1 || groupOf(*mActor) == groupOf(*player))) return true;
    return false;
}
template <int N> KEEP void Linked<N>::startNow() {                                                               // 0x16f540: has no profile counts
    if (!isActorAlive() || !mNumber) return;
    if (start<N>(mActor.get(), mNumber, mOnDone)) mIsStarted = true;
}
template <int N> KEEP void Shown<N>::setVisible(const Params& p) {                                              // 0x16e3c0
    if (!mPart->isActorAlive() || !mModel) return;
    int index = getInt(Params(p), "modelIndex");
    bool isVisible = getBool(Params(p), "visible");
    show<N>(mModel, index, isVisible);
}
// clear and the destructor call the destructor of the entries' callbacks with other counts, so clear is taken from the second instance.
template struct Linked<1>; template struct Linked<2>; template struct Shown<1>;
template <int N> KEEP void exchange(std::function<void(End<N>&)>& a, std::function<void(End<N>&)>& b) { a.swap(b); }     // so that swap stays a function of its own
template void exchange<1>(std::function<void(End<1>&)>&, std::function<void(End<1>&)>&);
}

namespace per {
// Lambdas that call a function if the actor is still there (0x15e260, 0x1633c0). They copy the parameters first and do not use them.
template <int N> bool restart(Linked<N>* p);
template <int N> struct CallsIfAlive {
    Linked<N>* mPart;
    std::function<void()> mCall;                 // 0x10
    void operator()(const Values& v) const { Values values(v); if (mPart->isActorAlive() && mCall) mCall(); }
};
template <int N> struct CallsAndRestarts {
    Linked<N>* mPart;
    std::function<void()> mCall;                 // 0x10
    bool mAgain;                                 // 0x40
    void operator()(const Values& v) const {
        Values values(v);
        Linked<N>* part = mPart;
        if (!part->isActorAlive() || !mCall) return;
        mCall();
        if (mAgain) restart<N>(part);
    }
};
template <class C> KEEP std::function<void(const Values&)> makeHandler(const C& c) { return c; }
template std::function<void(const Values&)> makeHandler(const CallsIfAlive<1>&);
template std::function<void(const Values&)> makeHandler(const CallsAndRestarts<1>&);
}

namespace per {
// Two more uses of the same checks (0x16fe70, 0x16ae00).
template <int N> void wake(const std::weak_ptr<Model<N>>* begin, const std::weak_ptr<Model<N>>* end);
template <int N> struct LinkedGroup : Linked<N> {
    KEEP void wakeGroup() const { if (this->isActorAlive()) wake<N>(this->mGroup.data(), this->mGroup.data() + this->mGroup.size()); }
    KEEP void setOnCall(const std::function<void(Called<N>&)>& f, const Values& v) { Values values(v); if (this->isActorAlive() && this->isOtherAlive()) this->mOnCall = f; }
};
template struct LinkedGroup<1>;
}

// The sound an actor plays until it is told to stop (0x162a20).
struct WithSound {
    char _0[0x1d8];
    int mSound;                                  // 0x1d8
    void stopSound();
};
KEEP void WithSound::stopSound() {
    int sound = mSound;
    if (!sound) return;
    Singleton<SoundManager>::instance().mPlayer->stop(sound);
    mSound = 0;
}

// Matched against the game (one address of each family):
// family 0x0162a20 _ZN9WithSound9stopSoundEv
// family 0x016e3c0 _ZN3per5ShownILi1EE10setVisibleERK6Params
// family 0x015d230 _ZN3per6LinkedILi1EE8setOnEndERKNSt3__18functionIFvRNS_3EndILi1EEEEEE
// family 0x007d0a0 _ZNK3per6LinkedILi1EE12isActorAliveEv
// family 0x015e3a0 _ZNK3per6LinkedILi1EE12isOtherAliveEv
// family 0x016fe70 _ZNK3per11LinkedGroupILi1EE9wakeGroupEv
// family 0x01633c0 _ZNK3per16CallsAndRestartsILi1EEclERK6Values
// family 0x015e260 _ZNK3per12CallsIfAliveILi1EEclERK6Values
// family 0x0171140 _ZN3per6LinkedILi1EED1Ev
// family 0x016ae00 _ZN3per11LinkedGroupILi1EE9setOnCallERKNSt3__18functionIFvRNS_6CalledILi1EEEEEERK6Values
// family 0x015d730 _ZNK3per6LinkedILi1EE15isInPlayerGroupEv
// family 0x016f540 _ZN3per6LinkedILi1EE8startNowEv
// family 0x0162410 _ZN3per6LinkedILi2EE5clearEv
