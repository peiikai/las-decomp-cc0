// Objects made with std::make_shared whose members get more than zeros. Class and member names are guesses, except nn::util::Vector3f.
// build: lto
#include <cfloat>
#include <memory>
namespace nn { namespace util {
struct alignas(16) Vector3f { long a, b; __attribute__((visibility("default"))) static const Vector3f ConstantZero; };
} }
namespace per {
struct Setup { char _0[0x38]; unsigned short mKind; char _3a[6]; int mIndex; };
struct Params;
struct Based : std::enable_shared_from_this<Based> { virtual ~Based(); };
using Held = std::shared_ptr<Based>;
struct Actor : Based {
    Actor(const Setup&);                                                // 0x001bdb0
    ~Actor() override;
    char _18[0x8c];
    unsigned short mTraits;                                             // 0x0a4
    char _a6[0x1fe];
};
template <int N> struct ParamOf { static const Params sParams; };

struct Slot { float mTime = -1.0f; short mCount = 0, mLast = -1; };
template <int N> struct SlottedBase : Actor {
    const Params* mParams = &ParamOf<N>::sParams;                       // 0x2a8
    Held mHeld[3];                                                      // 0x2b0
    int mIndex;                                                         // 0x2e0
    Slot mFirst, mSecond;                                               // 0x2e4, 0x2ec
    SlottedBase(const Setup& setup) : Actor(setup), mIndex(setup.mIndex) { mTraits |= 0x1001; }
    ~SlottedBase() override;
};
template <int N> struct alignas(16) Slotted : SlottedBase<N> {
    bool _2f4 = false;                                                  // 0x2f4
    Held mLast;                                                         // 0x2f8
    Slotted(const Setup& setup) : SlottedBase<N>(setup) {}
    ~Slotted() override;
};
struct Placed : Actor {
    Held mHeld[2];                                                      // 0x2a8
    nn::util::Vector3f mPlace = nn::util::Vector3f::ConstantZero;       // 0x2d0
    bool _2e0 = true;                                                   // 0x2e0
    Placed(const Setup& setup) : Actor(setup) { mTraits |= 0x1001; }
    ~Placed() override;
};
struct Listener { virtual ~Listener(); };
struct alignas(16) Listening : Actor, Listener {
    // 45 functions of its own; what they are is not known.
#define V5(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); virtual void a##4();
    V5(a) V5(b) V5(c) V5(d) V5(e) V5(f) V5(g) V5(h) V5(i)
    void* mBegin = nullptr; void* mEnd = nullptr; void* mCapacity = nullptr;    // 0x2b0
    Listening(const Setup& setup) : Actor(setup) { mTraits |= 0x805; }
    ~Listening() override;
};
typedef float V4 __attribute__((vector_size(16)));
struct Bounds { V4 mMin, mMax; };
struct alignas(16) Bounded : Actor {
    Held mHeld;                                                         // 0x2a8
    alignas(16) Bounds mBounds = {{FLT_MIN, FLT_MIN, FLT_MIN, 0}, {FLT_MAX, FLT_MAX, FLT_MAX, 0}};      // 0x2c0
    Bounded(const Setup& setup) : Actor(setup) { mTraits &= ~1; mTraits |= 0x4000; }
    ~Bounded() override;
};
struct SteppedBase : Actor {
    unsigned char mStep = 2;                                            // 0x2a4
    int mCount = 0;                                                     // 0x2a8
    void* _2b0 = nullptr; void* _2b8 = nullptr; void* _2c0 = nullptr;   // 0x2b0
    SteppedBase(const Setup& setup) : Actor(setup) { mTraits |= 0x4001; }
    ~SteppedBase() override;
};
struct alignas(16) Stepped : SteppedBase {
    Stepped(const Setup& setup) : SteppedBase(setup) {}
    ~Stepped() override;
};
struct Trait : Actor { Trait(const Setup& setup) : Actor(setup) { mTraits |= 0x1000; } ~Trait() override; };
struct CrowdBase : Trait {
    Held a0, a1, a2, a3, a4, a5, a6, a7, a8, a9;                        // 0x2a8
    CrowdBase(const Setup& setup) : Trait(setup) {}
    ~CrowdBase() override;
};
struct alignas(16) Crowd : CrowdBase {
    Held b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, c0, c1;                // 0x348
    Crowd(const Setup& setup) : CrowdBase(setup) { mTraits |= 8; }
    ~Crowd() override;
};
struct SearcherBase : Actor {
    Held a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, b0, b1, b2;            // 0x2a8
    void* _378 = nullptr; void* _380 = nullptr;                         // 0x378
    int _388 = 0; bool _38c = false;                                    // 0x388
    SearcherBase(const Setup& setup) : Actor(setup) { mTraits |= 0x400; }
    ~SearcherBase() override;
};
struct alignas(16) Searcher : SearcherBase {
    Held mTarget;                                                       // 0x390
    nn::util::Vector3f mPlace = nn::util::Vector3f::ConstantZero;       // 0x3a0
    void* _3b0 = nullptr;                                               // 0x3b0
    float mDistance = FLT_MAX;                                          // 0x3b8
    bool _3bc = false;                                                  // 0x3bc
    Searcher(const Setup& setup) : SearcherBase(setup) {}
    ~Searcher() override;
};
struct ActorBase : Based { ActorBase(const Setup&); ~ActorBase() override; char _18[0x3cc]; };                 // 0x0ce92c0
struct alignas(16) Chosen : ActorBase {
    const Params* mParams;                                              // 0x3e8
    Held mHeld[3];                                                      // 0x3f0
    void* _420 = nullptr;                                               // 0x420
    int _428 = 0;                                                       // 0x428
    bool _42c = true;                                                   // 0x42c
    Chosen(const Setup& setup) : ActorBase(setup), mParams(setup.mKind == 0x261 ? &ParamOf<3>::sParams : &ParamOf<2>::sParams) {}
    ~Chosen() override;
};
struct BossBase : Based { BossBase(const Setup&); ~BossBase() override; char _18[0xa14]; };                    // 0x0b57600
struct SignalBase { virtual ~SignalBase(); void* _08 = nullptr; void* _10 = nullptr; void* _18 = nullptr; };
struct Signal : SignalBase { ~Signal() override; };                     // vtable 0x1b60848
struct alignas(16) Boss : BossBase {
    Signal mSignal;                                                     // 0xa30
    Held mTwo[2];                                                       // 0xa50
    char _a70[0x20];
    int mCount = 0;                                                     // 0xa90
    Held mThird, mFourth, mFifth;                                       // 0xa98
    nn::util::Vector3f mPlace = nn::util::Vector3f::ConstantZero;       // 0xad0
    Held mSixth;                                                        // 0xae0
    int _af0 = 0; bool _af4 = false;                                    // 0xaf0
    Boss(const Setup& setup) : BossBase(setup) {}
    ~Boss() override;
};
}
#define MAKE(Name_, ...) __attribute__((used)) void make##Name_(std::shared_ptr<per::Based>& p, const per::Setup& setup) { p = std::make_shared<__VA_ARGS__>(setup); p = std::make_shared<__VA_ARGS__>(setup); }

// family 0x0c8a940 _ZNSt3__110shared_ptrIN3per7SlottedILi0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(A, per::Slotted<0>)
// family 0x0a9f250 _ZNSt3__110shared_ptrIN3per7SlottedILi1EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(B, per::Slotted<1>)
// family 0x0a770a0 _ZNSt3__110shared_ptrIN3per6PlacedEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Placed, per::Placed)
// family 0x09bcb50 _ZNSt3__110shared_ptrIN3per9ListeningEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Listening, per::Listening)
// family 0x0e23b00 _ZNSt3__110shared_ptrIN3per7BoundedEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Bounded, per::Bounded)
// family 0x0e12d30 _ZNSt3__110shared_ptrIN3per7SteppedEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Stepped, per::Stepped)
// family 0x0b32100 _ZNSt3__110shared_ptrIN3per5CrowdEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Crowd, per::Crowd)
// family 0x0ced840 _ZNSt3__110shared_ptrIN3per6ChosenEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Chosen, per::Chosen)
// family 0x08f8910 _ZNSt3__110shared_ptrIN3per8SearcherEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Searcher, per::Searcher)
// family 0x0b644a0 _ZNSt3__110shared_ptrIN3per4BossEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Boss, per::Boss)
