// Objects that own one part ("Npc", "Obj") and go on when it is loaded: families/lib/npc.cpp, for the classes that do something else
// first or choose between two classes of the part. The number in the class names is only a number. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"

namespace per { template <int N> struct Owner; template <int N> struct Piece; }
#define KEEP_RELEASE(N) namespace std { inline namespace __1 { \
template <> __attribute__((noinline)) inline shared_ptr<per::Owner<N>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } \
template <> __attribute__((noinline)) inline shared_ptr<per::Piece<N>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } }}
KEEP_RELEASE(1) KEEP_RELEASE(2) KEEP_RELEASE(3) KEEP_RELEASE(4) KEEP_RELEASE(5) KEEP_RELEASE(6) KEEP_RELEASE(7) KEEP_RELEASE(8)
KEEP_RELEASE(9) KEEP_RELEASE(10)
KEEP_RELEASE(11) KEEP_RELEASE(12) KEEP_RELEASE(15) KEEP_RELEASE(16) KEEP_RELEASE(17)
// Two classes keep only one of the two functions.
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Owner<13>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::Piece<14>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
}}
#include "actor/Ui.h"
#include "actor/Factory.h"

void addInto(std::shared_ptr<DeferredInit>* out, Node* parent, const Name& name);
__attribute__((noinline)) inline std::shared_ptr<DeferredInit> addDeferredInit(Node* parent, const Name& name) {          // 0x003b920, body not written here
    std::shared_ptr<DeferredInit> made;
    addInto(&made, parent, name);
    return made;
}

namespace per {
struct Loading { virtual ~Loading(); virtual Signal& ended(); };
inline void whenLoaded(std::shared_ptr<Loading> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}
inline void whenEnded(const std::shared_ptr<Loading>& w, std::function<void()> f) {         // the same, but the caller keeps the pointer
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}
// The same as whenLoaded for a class that had run counts of its own.
template <int N> struct LoadingOf { virtual ~LoadingOf(); virtual Signal& ended(); };
template <int N> inline void whenLoaded(std::shared_ptr<LoadingOf<N>> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}
template <int N> struct Awaited { typedef Loading Type; };
#define OWN_LOADING(N) template <> struct Awaited<N> { typedef LoadingOf<N> Type; };
OWN_LOADING(12)
template <int N> struct PieceBase : Node {
    char _88[0x1d8 - 0x88];
    std::shared_ptr<typename Awaited<N>::Type> mLoading;           // 0x1d8, guess: ends when everything is loaded
};
template <int N> struct Piece : PieceBase<N> {};
template <int N> struct Held { typedef Piece<N> Type; };         // the class that the owner's pointer is for: some take the base class
#define HOLDS_BASE(N) template <> struct Held<N> { typedef PieceBase<N> Type; };
HOLDS_BASE(9) HOLDS_BASE(10) HOLDS_BASE(12) HOLDS_BASE(13) HOLDS_BASE(14)
template <int N, int cKind> Piece<N>* newPiece(Node* parent, const Name& name);
// Shortened here: the real body is in component/add.cpp. cKind: which class of the part it makes.
template <int N, int cKind = 0> __attribute__((noinline)) std::shared_ptr<Piece<N>> addPiece(Node* parent, const Name& name) { return std::shared_ptr<Piece<N>>(newPiece<N, cKind>(parent, name)); }

template <int N> Piece<N>* newPiece(Node* parent, const Name& name, const char* const& text);
template <int N> __attribute__((noinline)) std::shared_ptr<Piece<N>> addPiece(Node* parent, const Name& name, const char* const& text) { return std::shared_ptr<Piece<N>>(newPiece<N>(parent, name, text)); }

struct Place {                                   // a number from the level: 3 says that it is there
    int mValue; unsigned char mKind;
    template <class T> void read(T& out) const { if (mKind == 3) out = mValue; }
    template <class T> void read(T& out, int max) const { if (mKind == 3 && mValue <= max) out = T((unsigned char)mValue == 1); }
    void readKind(unsigned char& out, int max) const { if (mKind == 3 && mValue <= max) out = mValue; }
};
struct Flag { char _0[0x78]; unsigned char mKind; };
bool isSet(const Flag* flag, long index) noexcept;       // 0x0023490
struct OwnerBase : Node {
    char _88[0xa0 - 0x88];
    unsigned short mType;                        // 0xa0: which actor it is
    char _a2[0xbc - 0xa2];
    Place mPlaces[3];                            // 0xbc
    Place mPlace3;                               // 0xd4
    char _dc[0x250 - 0xdc];
    Flag* mFlag;                                 // 0x250: which saved flag belongs to it
    char _258[0x2a8 - 0x258];
};
template <class T, int cSteps> struct StepList { // actor/EnemyStates.h
    struct Step { void (T::*enter)(); void (T::*update)(); void (T::*leave)(); };
    char _0[0x40];
    T* mOwner;                                   // 0x40
    Step mSteps[cSteps];                         // 0x48
    void* mNamesTable;
    unsigned char mOff[(cSteps + 7) / 8];
    const char* mNames[cSteps];
    void change(unsigned char step) noexcept;
    void set(int i, const char* name, void (T::*enter)(), void (T::*update)(), void (T::*leave)()) {
        mSteps[i].enter = enter;
        mSteps[i].update = update;
        mOff[i / 8] = 0;
        mSteps[i].leave = leave;
        mNames[i] = name;
    }
};
// What each class has of its own: the members in front of the part, and what it does before it makes the part.
template <int N> struct Members;

struct Nothing {};
struct Quiet : OwnerBase { typedef Nothing Rest; void begin() {} void read(Nothing&) {} };
template <class T, int cSteps, int cGap> struct Stepping : OwnerBase {
    char _2a8[8];
    StepList<T, cSteps> mSteps;                  // 0x2b0
    char _gap[cGap];
    typedef Nothing Rest;
    void read(Nothing&) {}
};

struct Rest1 { char _2b8[0x10]; unsigned char _2c8; int _2cc, _2d0; };
template <> struct Members<1> : OwnerBase {
    typedef Rest1 Rest;
    void begin() {}
    void read(Rest& r) { mPlaces[0].read(r._2c8); mPlaces[1].read(r._2cc); mPlaces[2].read(r._2d0); }
};
template <> struct Members<2> : Quiet {};
template <> struct Members<3> : Quiet {};
template <> struct Members<9> : Quiet {};
template <> struct Members<10> : Quiet {};
template <> struct Members<12> : Quiet {};
template <> struct Members<13> : Quiet {};
template <> struct Members<14> : Quiet {};
template <> struct Members<4> : Stepping<Members<4>, 2, 24> {
    void enter0(); void update0(); void enter1(); void update1();
    void begin() {
        mSteps.mOwner = this;
        mSteps.set(0, "Wait", &Members::enter0, &Members::update0, nullptr);
        mSteps.set(1, "Fall", &Members::enter1, &Members::update1, nullptr);
    }
};
template <> struct Members<5> : Stepping<Members<5>, 3, 104> {
    void enter0(); void update0(); void enter1(); void update1(); void enter2(); void update2();
    void begin() {
        mSteps.mOwner = this;
        mSteps.set(0, "Wait", &Members::enter0, &Members::update0, nullptr);
        mSteps.set(1, "On", &Members::enter1, &Members::update1, nullptr);
        mSteps.set(2, "End", &Members::enter2, &Members::update2, nullptr);
    }
};
template <> struct Members<6> : Stepping<Members<6>, 3, 48> {
    void enter0(); void update0(); void enter1(); void update1(); void enter2(); void update2();
    void begin() {
        mSteps.mOwner = this;
        mSteps.set(0, "Wait", &Members::enter0, &Members::update0, nullptr);
        mSteps.set(1, "Open", &Members::enter1, &Members::update1, nullptr);
        mSteps.set(2, "End", &Members::enter2, &Members::update2, nullptr);
    }
};
template <> struct Members<7> : Stepping<Members<7>, 4, 56> {
    void enter0(); void update0(); void enter1(); void update1(); void enter2(); void update2(); void update3();
    void begin() {
        mSteps.mOwner = this;
        mSteps.set(0, "Wait", &Members::enter0, &Members::update0, nullptr);
        mSteps.set(1, "Break", &Members::enter1, &Members::update1, nullptr);
        mSteps.set(2, "Invalid", &Members::enter2, &Members::update2, nullptr);
        mSteps.set(3, "End", nullptr, &Members::update3, nullptr);
    }
};
template <> struct Members<8> : Stepping<Members<8>, 4, 40> {
    void enter0(); void update0(); void enter1(); void update1(); void enter2(); void update2(); void enter3(); void update3();
    void begin() {
        mSteps.mOwner = this;
        mSteps.set(0, "Wait", &Members::enter0, &Members::update0, nullptr);
        mSteps.set(1, "RemoveKey", &Members::enter1, &Members::update1, nullptr);
        mSteps.set(2, "Open", &Members::enter2, &Members::update2, nullptr);
        mSteps.set(3, "End", &Members::enter3, &Members::update3, nullptr);
    }
};

template <int N> struct Owner : Members<N> {
    static const Type& type() { return TypeOf<Owner>::get(); }
    std::shared_ptr<typename Held<N>::Type> mPiece;
    typename Members<N>::Rest mRest;
    void setUp();
    void onLoaded(const DeferredInit* init);           // guess
};
template <int N> struct InitOf { typedef DeferredInit Type; };       // one class keeps it as constant: other run counts
template <> struct InitOf<14> { typedef const DeferredInit Type; };
template <int N> struct OnLoaded { std::shared_ptr<Owner<N>> mSelf; std::shared_ptr<typename InitOf<N>::Type> mInit; void operator()() const { mSelf->onLoaded(mInit.get()); } };

template <int N> __attribute__((used)) std::shared_ptr<Owner<N>> ownerOf(const Node* n) { return sharedFrom<Owner<N>>(n->weak_from()); }   // some other user

// A macro, so that every class has the function written out: the places of the local objects show that the part is made in it.
#define SETUP(N, ...) template <> __attribute__((used)) void Owner<N>::setUp() { \
    begin(); \
    std::shared_ptr<Owner> self = sharedFrom<Owner>(weak_from()); \
    read(mRest); \
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12)); \
    __VA_ARGS__ \
    if (mPiece) whenLoaded(mPiece->mLoading, OnLoaded<N>{self, init}); \
    else destroy(this); \
} template std::shared_ptr<Owner<N>> ownerOf<N>(const Node*);
#define PLAIN(N, NAME, LENGTH) SETUP(N, mPiece = addPiece<N>(this, Name(NAME, LENGTH));)
#define EITHER(N, TYPE1, TYPE2) SETUP(N, switch (mType) { \
    case TYPE1: mPiece = addPiece<N COMMA 1>(this, Name("Obj", 3)); break; \
    case TYPE2: mPiece = addPiece<N COMMA 2>(this, Name("Obj", 3)); break; \
    })
#define COMMA ,
// family 0x0c55950 _ZN3per5OwnerILi1EE5setUpEv
PLAIN(1, "NpcComponent", 12)
// family 0x0c77db0 _ZN3per5OwnerILi2EE5setUpEv
EITHER(2, 0x101, 0x1a8)
// family 0x0a9c230 _ZN3per5OwnerILi3EE5setUpEv
EITHER(3, 0x1bb, 0x1bc)
// family 0x0a983f0 _ZN3per5OwnerILi4EE5setUpEv
PLAIN(4, "Obj", 3)
// family 0x0b90bd0 _ZN3per5OwnerILi5EE5setUpEv
PLAIN(5, "Obj", 3)
// family 0x0bff2a0 _ZN3per5OwnerILi6EE5setUpEv
PLAIN(6, "Obj", 3)
// family 0x0c19110 _ZN3per5OwnerILi7EE5setUpEv
PLAIN(7, "Obj", 3)
// family 0x0aa2c10 _ZN3per5OwnerILi8EE5setUpEv
EITHER(8, 0xee, 0x255)
// family 0x09dd510 _ZN3per5OwnerILi9EE5setUpEv
PLAIN(9, "Npc", 3)
// family 0x0a38620 _ZN3per5OwnerILi10EE5setUpEv
SETUP(10, mPiece = addPiece<10>(this, Name("Npc", 3), mType == 0x16d ? "NpcSkeletalGuardRed" : "NpcSkeletalGuardBlue");)
// Here the function for later only looks at the object, and the steps come last.
template <int N> struct OnLoadedWeak { std::weak_ptr<Owner<N>> mSelf; std::shared_ptr<const DeferredInit> mInit; void operator()() const { if (std::shared_ptr<Owner<N>> o = mSelf.lock()) o->onLoaded(mInit.get()); } };
template <> struct Owner<11> : OwnerBase {
    static const Type& type() { return TypeOf<Owner>::get(); }
    std::shared_ptr<Piece<11>> mPiece;           // 0x2a8
    char _2b8[0x18];
    StepList<Owner, 3> mSteps;                   // 0x2d0
    void setUp();
    void onLoaded(const DeferredInit* init);
    void enterIdle(); void updateIdle(); void enterFly(); void updateFly(); void enterEvent(); void updateEvent();
};
// family 0x0980d60 _ZN3per5OwnerILi11EE5setUpEv
__attribute__((used)) void Owner<11>::setUp() {
    std::weak_ptr<Owner> self = sharedFrom<Owner>(weak_from());
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12));
    mPiece = addPiece<11>(this, Name("Npc", 3));
    if (!mPiece) {
        destroy(this);
        return;
    }
    std::shared_ptr<Loading> loading = mPiece->mLoading;
    whenEnded(loading, OnLoadedWeak<11>{self, init});
    mSteps.mOwner = this;
    mSteps.set(0, "Idle", &Owner::enterIdle, &Owner::updateIdle, nullptr);
    mSteps.set(1, "Fly", &Owner::enterFly, &Owner::updateFly, nullptr);
    mSteps.set(2, "Event", &Owner::enterEvent, &Owner::updateEvent, nullptr);
    mSteps.change(0);
}
template std::shared_ptr<Owner<11>> ownerOf<11>(const Node*);
template <int N> struct OnLoadedKept { const std::weak_ptr<Owner<N>> mSelf; std::shared_ptr<const DeferredInit> mInit; void operator()() const { if (std::shared_ptr<Owner<N>> o = mSelf.lock()) o->onLoaded(mInit.get()); } };       // const: copied where the others are moved
// family 0x09f8090 _ZN3per5OwnerILi12EE5setUpEv
template <> __attribute__((used)) void Owner<12>::setUp() {
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12));
    mPiece = addPiece<12>(this, Name("Npc", 3));
    if (!mPiece) {
        destroy(this);
        return;
    }
    std::weak_ptr<Owner> self = sharedFrom<Owner>(weak_from());
    whenLoaded(mPiece->mLoading, OnLoadedKept<12>{self, init});
}
template std::shared_ptr<Owner<12>> ownerOf<12>(const Node*);
// family 0x0942480 _ZN3per5OwnerILi13EE5setUpEv
PLAIN(13, "Npc", 3)
// family 0x0a80010 _ZN3per5OwnerILi14EE5setUpEv
PLAIN(14, "Npc", 3)
struct Rest15 { char _2b8[0x18]; bool mWasSet; };
template <> struct Members<15> : OwnerBase { typedef Rest15 Rest; void begin() {} void read(Rest15&) {} };
// family 0x0b20d70 _ZN3per5OwnerILi15EE5setUpEv
template <> __attribute__((used)) void Owner<15>::setUp() {
    std::shared_ptr<Owner> self = sharedFrom<Owner>(weak_from());
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12));
    mPiece = addPiece<15>(this, Name("Npc", 3));
    if (!mPiece) {
        destroy(this);
        return;
    }
    std::shared_ptr<Loading> loading = mPiece->mLoading;
    whenEnded(loading, OnLoaded<15>{self, init});
    mRest.mWasSet = isSet(mFlag, 0);
}
template std::shared_ptr<Owner<15>> ownerOf<15>(const Node*);

// Doors that open and close. The three tables are numbers for the shape that blocks the way.
extern const float cDoorShape[33], cPanelDoorShape[33], cPotDoorShape[33];          // 0x16fdb7c, 0x16fdc00, 0x16fdc84
struct Rest16 { char _490[0x11]; unsigned char mKind, mStart; bool mClosed, mFlag4, mFlag5; const float* mShape; };
template <> struct Members<16> : Stepping<Members<16>, 5, 0x60> {
    typedef Rest16 Rest;
    void update0(); void update1(); void update2(); void update3(); void update4();
    void begin() {
        mSteps.mOwner = this;
        mSteps.set(0, "OpenWait", nullptr, &Members::update0, nullptr);
        mSteps.set(1, "CloseWait", nullptr, &Members::update1, nullptr);
        mSteps.set(2, "Open", nullptr, &Members::update2, nullptr);
        mSteps.set(3, "Close", nullptr, &Members::update3, nullptr);
        mSteps.set(4, "End", nullptr, &Members::update4, nullptr);
    }
};
template <int N, int cKind, int L> __attribute__((noinline)) std::shared_ptr<Piece<N>> addPiece(Node* parent, const Name& name, const char (&text)[L]) { return std::shared_ptr<Piece<N>>(newPiece<N>(parent, name, text)); }
// OPEN: 0x0abed70 _ZN3per5OwnerILi16EE5setUpEv
template <> __attribute__((used)) void Owner<16>::setUp() {
    mPlaces[0].readKind(mRest.mKind, 1);
    mPlaces[1].readKind(mRest.mStart, 2);
    mRest.mClosed = mRest.mStart < 2;
    mPlaces[2].read(mRest.mFlag4, 1);
    mPlace3.read(mRest.mFlag5, 1);
    begin();
    std::shared_ptr<Owner> self = sharedFrom<Owner>(weak_from());
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12));
    switch (mType) {
    case 0xef: mPiece = addPiece<16, 1>(this, Name("Obj", 3)); mRest.mShape = cDoorShape; break;
    case 0x149: mPiece = addPiece<16, 0>(this, Name("Obj", 3), "ObjClosedPotDoor"); mRest.mShape = cPotDoorShape; break;
    case 0x228: mPiece = addPiece<16, 2>(this, Name("Obj", 3)); mRest.mShape = cPanelDoorShape; break;
    case 0x24f: mPiece = addPiece<16, 0>(this, Name("Obj", 3), "PanelBlockedDoor"); mRest.mShape = cDoorShape; break;
    }
    if (mPiece) whenLoaded(mPiece->mLoading, OnLoaded<16>{self, init});
    else destroy(this);
}
template std::shared_ptr<Owner<16>> ownerOf<16>(const Node*);

template <> struct Members<17> : Stepping<Members<17>, 2, 8> {
    void update0(); void enter1(); void update1();
    void begin() {
        mSteps.mOwner = this;
        mSteps.set(0, "Wait", nullptr, &Members::update0, nullptr);
        mSteps.set(1, "Hide", &Members::enter1, &Members::update1, nullptr);
    }
};
// family 0x0bfb500 _ZN3per5OwnerILi17EE5setUpEv
template <> __attribute__((used)) void Owner<17>::setUp() {
    if (!mFlag || mFlag->mKind == 4 || isSet(mFlag, 0)) {
        destroy(this);
        return;
    }
    std::shared_ptr<Owner> self = sharedFrom<Owner>(weak_from());
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12));
    mPiece = addPiece<17>(this, Name("Obj", 3));
    if (!mPiece) {
        destroy(this);
        return;
    }
    std::shared_ptr<Loading> loading = mPiece->mLoading;
    whenEnded(loading, OnLoaded<17>{self, init});
    begin();
}
template std::shared_ptr<Owner<17>> ownerOf<17>(const Node*);
}
