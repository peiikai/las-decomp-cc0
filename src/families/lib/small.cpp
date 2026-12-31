// build: lto
// Short members of many different classes. All names are guesses.
#include <functional>
#include <memory>

#define KEEP __attribute__((used))

struct Object;

namespace per {
template <int N> struct Part { int _0; };

// A std::function called through its own operator(), which the game kept as a function where the call never ran (0x8ef60).
template <int N> KEEP void call(const std::function<void(Part<N>&)>& f, Part<N>& p) { f(p); }
template void call<1>(const std::function<void(Part<1>&)>&, Part<1>&);

// Ends an object and gives its memory back (0xfeffd0).
struct Destroyed { virtual void v0(); virtual void v1(); virtual void end(); };
void release(Destroyed* p);
struct Destroyer { void operator()(Destroyed* p) const; };
KEEP void Destroyer::operator()(Destroyed* p) const { p->end(); release(p); }

// Tells an object and marks another one (0xa6a570).
struct Told { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
    virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void tell(); };
struct Marked { char _0[0x58]; bool mIsMarked; };
struct Teller { void* _0; Told* mTold; void* _10; Marked* mMarked; void tell(); };
KEEP void Teller::tell() { mTold->tell(); mMarked->mIsMarked = true; }

// Passes four settings of its own on to a shared function (0x179ae0).
struct Result { Result(const void* s, const void* a); Result(const Result&); ~Result(); void* _0; void set(float first, float second); void mark(bool third, bool fourth); };
template <int N> struct Settings {
    char _8[0x284]; float mFirst, mSecond; bool mThird, mFourth;       // 0x28c
    virtual Result make(void* a, float x, float y) const { return makeWith(a, x, y, mFirst, mSecond, mThird, mFourth, nullptr); }
    Result makeWith(void* a, float x, float y, float first, float second, bool third, bool fourth, void* unused) const;
};
template <int N> Result Settings<N>::makeWith(void* a, float x, float y, float first, float second, bool third, bool fourth, void* unused) const {    // stands for 0x179b90 and others
    Result r(this, a);
    r.set(x, y); r.set(first, second); r.mark(third, fourth);
    return r;
}
template <int N> KEEP void useSettings(const Settings<N>& s, void* a, void* b) { s.makeWith(b, 1, 2, 3, 4, true, false, nullptr); s.makeWith(a, 1, 2, 3, 4, true, false, nullptr); }
template void useSettings<1>(const Settings<1>&, void*, void*);
template struct Settings<1>;
KEEP void constructSettings(void* p) { new (p) Settings<1>; }

// Makes an object and returns it as a pointer to its base class (0x19ed0).
template <int N> struct Base { char _0[8]; };
template <int N> struct Derived : Base<N> { Derived(); };
template <int N> std::shared_ptr<Derived<N>> create() { return std::make_shared<Derived<N>>(); }
template <int N> std::shared_ptr<Base<N>> createBase() { return create<N>(); }
template <int N> KEEP void useBase(std::shared_ptr<Base<N>>& p, std::shared_ptr<Base<N>>& q) { p = createBase<N>(); q = createBase<N>(); }
template void useBase<1>(std::shared_ptr<Base<1>>&, std::shared_ptr<Base<1>>&);
template <int N> KEEP void createInto(std::shared_ptr<Derived<N>>& p) { p = create<N>(); }
template void createInto<1>(std::shared_ptr<Derived<1>>&);

// Lets go of a part and then does what the base class does (0x942930; 0x15e330 stops the part first).
template <int N> struct Playing { int _0; };
void stop(Playing<1>* p);
struct Basic { void leave(); char _0[0x1c8]; };
struct WithPart : Basic { std::shared_ptr<Playing<1>> mPlaying; char _1d8[0xd0]; std::shared_ptr<Playing<2>> mPart; void leave(); void stopPlaying(); };
KEEP void WithPart::leave() { mPart.reset(); Basic::leave(); }
KEEP void WithPart::stopPlaying() { if (mPlaying) stop(mPlaying.get()); mPlaying.reset(); }

// Weak callbacks that only ask whether the object still exists, not whether it is alive (0x22e3f0, 0x1e5e00, 0x15d100).
struct Answer { unsigned char kind, value; };
template <int N> struct Target { Answer ask(void* a, void* b); void push(void* a, void* b, bool c); char _0[0x160]; bool mIsQuiet; };
void playDefault(void* a);
template <int N> struct WeakCallback {
    std::weak_ptr<Target<N>> mTarget;
    KEEP Answer ask(void* a, void* b) const {
        auto target = mTarget.lock();
        if (!target) return {3, 0};
        return target->ask(a, b);
    }
    KEEP void push(void* a, void* b) const {
        auto target = mTarget.lock();
        if (target) target->push(a, b, false);
    }
};
template struct WeakCallback<1>;
struct Speaker { char _0[0x40]; std::weak_ptr<Target<1>> mTarget; void play(void* a) const; };
KEEP void Speaker::play(void* a) const {
    auto target = mTarget.lock();
    if (!target || !target->mIsQuiet) playDefault(a);
}

// Adds a function to a list; the list takes it by value (0x15d480).
template <int N> struct FunctionList { void add(const Part<N>& key, std::function<void(Part<N>&)> f); };
struct WithList { char _0[0x98]; FunctionList<1> mList; void add(const Part<1>& key, const std::function<void(Part<1>&)>& f); };
KEEP void WithList::add(const Part<1>& key, const std::function<void(Part<1>&)>& f) { mList.add(key, f); }

// Made on first use (guess: the state of the game's settings).
struct Global {
    Global();                                    // 0xcdf1c0
    ~Global();                                   // 0xcdf010
    char _0[0x15e0];
    unsigned char mChoice;                       // 0x15e0
    char _15e1[0x33f];
    static std::unique_ptr<Global> sInstance;    // 0x1cb9fb8
    static Global& instance() { if (!sInstance) sInstance.reset(new Global); return *sInstance; }
};
bool isSecond(unsigned char choice);                        // 0xce4d80
KEEP bool isGlobalOn() { return Global::instance().mChoice != 0; }                                                       // 0x16c6b0
KEEP int getGlobalChoice() { return Global::instance().mChoice ? (isSecond(Global::instance().mChoice) ? 2 : 1) : 0; }    // 0x16c7c0

// A sound that belongs to an actor: stops it if the actor is still there and forgets both (0x162760).
struct Voice { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void stop(int handle); };
struct Sounder { char _0[0x40]; unsigned mFlags; char _44[0x274]; Voice* mVoice; };          // 0x2b8
struct Glower { char _0[0x40]; unsigned mFlags; char _44[0x2cc]; Voice* mEffects; };         // 0x310
inline bool isThere(std::shared_ptr<Sounder> p) { return p && !(p->mFlags & 0x40000000); }
inline bool isThere(std::shared_ptr<Glower> p) { return p && !(p->mFlags & 0x40000000); }
struct Stopper { char _0[0xd8]; int mHandle; std::weak_ptr<Sounder> mActor; int mEffect; std::weak_ptr<Glower> mEffectActor; void stop(); void stopEffect(); };
KEEP void Stopper::stop() {
    if (mHandle) {
        auto actor = mActor.lock();
        if (isThere(actor)) actor->mVoice->stop(mHandle);
        mHandle = 0;
    }
    mActor.reset();
}
KEEP void Stopper::stopEffect() {                // 0x1628c0
    if (mEffect) {
        auto actor = mEffectActor.lock();
        if (isThere(actor)) actor->mEffects->stop(mEffect);
        mEffect = 0;
    }
    mEffectActor.reset();
}

// A stream that writes to a string: the deleting destructor of its virtual base (0x763c0).
struct StreamBase { virtual ~StreamBase(); char _8[0x90]; };
template <int N> struct Stream : virtual StreamBase { ~Stream() override; void* _8; };
template <int N> void closed(Stream<N>* s);
template <int N> Stream<N>::~Stream() { closed<N>(this); }
template struct Stream<1>;
}


// Matched against the game (one address of each family):
// family 0x0162760 _ZN3per7Stopper4stopEv
// family 0x01628c0 _ZN3per7Stopper10stopEffectEv
// family 0x016c7c0 _ZN3per15getGlobalChoiceEv
// family 0x016c6b0 _ZN3per10isGlobalOnEv
// family 0x015e330 _ZN3per8WithPart11stopPlayingEv
// family 0x015d100 _ZNK3per7Speaker4playEPv
// family 0x01e5e00 _ZNK3per12WeakCallbackILi1EE4pushEPvS2_
// family 0x0942930 _ZN3per8WithPart5leaveEv
// family 0x0feffd0 _ZNK3per9DestroyerclEPNS_9DestroyedE
// family 0x0019ed0 _ZN3per10createBaseILi1EEENSt3__110shared_ptrINS_4BaseIXT_EEEEEv
// family 0x0179ae0 _ZNK3per8SettingsILi1EE4makeEPvff
// family 0x0a6a570 _ZN3per6Teller4tellEv
// family 0x008ef60 _ZNKSt3__18functionIFvRN3per4PartILi1EEEEEclES4_
