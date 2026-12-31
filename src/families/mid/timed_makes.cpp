// Objects made with std::make_shared that hold a pointer to their parameters and a value that runs over a number of frames.
// Class and member names are guesses, except nn::util::Vector3f.
// build: lto
#include <memory>
namespace nn { namespace util {
struct Vector3f { long a, b; __attribute__((visibility("default"))) static const Vector3f ConstantZero; };
} }
namespace per {
struct Setup { char _0[0x40]; int mIndex; };
struct Params;
struct Based : std::enable_shared_from_this<Based> { virtual ~Based(); };
struct Actor : Based {
    Actor(const Setup&);                                                // 0x001bdb0
    ~Actor() override;
    char _18[0x8c];
    unsigned short mTraits;                                             // 0x0a4
    char _a6[0x202];
};
template <int N> struct ParamOf { static const Params sParams; };
// Holds a value that runs over a number of frames.
template <int N, int Frames> struct Timed : Actor {
    const Params* mParams = &ParamOf<N>::sParams;                       // 0x2a8
    int mIndex;                                                         // 0x2b0
    std::shared_ptr<Based> mFirst, mSecond;                             // 0x2b8, 0x2c8
    alignas(16) nn::util::Vector3f mValue = nn::util::Vector3f::ConstantZero;  // 0x2e0
    float mScale[3] = {1.0f, 1.0f, 1.0f};                               // 0x2f0
    float mStep;                                                        // 0x2fc
    unsigned short mTime, mFrames;                                      // 0x300
    bool _304 = false, _305 = false;                                    // 0x304
    Timed(const Setup& setup) : Actor(setup), mIndex(setup.mIndex), mStep(1.0f / Frames) {
        mTraits |= 0x1001;
        start(Frames);
    }
    ~Timed() override;
    void start(unsigned short frames) { mTime = 0; mFrames = frames; }
};
// Some classes set a trait once more in their own constructor.
template <int N, int Frames, int Count, bool Again = false> struct Holder : Timed<N, Frames> {
    std::shared_ptr<Based> mHeld[Count];                                // 0x308
    Holder(const Setup& setup) : Timed<N, Frames>(setup) { if (Again) this->mTraits |= 1; }
    ~Holder() override;
};
struct Flagged : Timed<12, 240> {
    std::shared_ptr<Based> mHeld;                                       // 0x308
    bool _318 = false, _319 = false;                                    // 0x318
    Flagged(const Setup& setup) : Timed(setup) {}
    ~Flagged() override;
};
struct Switched : Timed<13, 120> {
    std::shared_ptr<Based> mHeld[3];                                    // 0x308
    bool _338 = true, _339 = false;                                     // 0x338
    Switched(const Setup& setup) : Timed(setup) {}
    ~Switched() override;
};
struct Doubled : Timed<14, 240> {                                            // has pointer and number once more
    const Params* mOwnParams = &ParamOf<14>::sParams;                   // 0x308
    int mOwnIndex;                                                      // 0x310
    std::shared_ptr<Based> mHeld[3];                                    // 0x318
    bool _348 = false;                                                  // 0x348
    Doubled(const Setup& setup) : Timed(setup), mOwnIndex(setup.mIndex) {}
    ~Doubled() override;
};
}
#define MAKE(Name_, ...) __attribute__((used)) void make##Name_(std::shared_ptr<per::Based>& p, const per::Setup& setup) { p = std::make_shared<__VA_ARGS__>(setup); p = std::make_shared<__VA_ARGS__>(setup); }

// family 0x0a5d0f0 _ZNSt3__110shared_ptrIN3per6HolderILi0ELi120ELi1ELb0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(A, per::Holder<0, 120, 1>)
// family 0x0b99f80 _ZNSt3__110shared_ptrIN3per6HolderILi1ELi240ELi1ELb0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(B, per::Holder<1, 240, 1>)
// family 0x0be85e0 _ZNSt3__110shared_ptrIN3per6HolderILi2ELi120ELi1ELb1EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(C, per::Holder<2, 120, 1, true>)
// family 0x0aa0a30 _ZNSt3__110shared_ptrIN3per6HolderILi3ELi240ELi2ELb0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(D, per::Holder<3, 240, 2>)
// family 0x0b4ad80 _ZNSt3__110shared_ptrIN3per6HolderILi4ELi180ELi2ELb0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(E, per::Holder<4, 180, 2>)
// family 0x0b55350 _ZNSt3__110shared_ptrIN3per6HolderILi5ELi240ELi2ELb0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(F, per::Holder<5, 240, 2>)
// family 0x0b82770 _ZNSt3__110shared_ptrIN3per6HolderILi6ELi75ELi2ELb0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(G, per::Holder<6, 75, 2>)
// family 0x0a6d410 _ZNSt3__110shared_ptrIN3per6HolderILi7ELi120ELi2ELb1EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(H, per::Holder<7, 120, 2, true>)
// family 0x0b45350 _ZNSt3__110shared_ptrIN3per6HolderILi8ELi240ELi2ELb1EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(I, per::Holder<8, 240, 2, true>)
// family 0x0cb87a0 _ZNSt3__110shared_ptrIN3per6HolderILi9ELi240ELi2ELb1EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(J, per::Holder<9, 240, 2, true>)
// family 0x0c88790 _ZNSt3__110shared_ptrIN3per6HolderILi10ELi240ELi5ELb0EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
MAKE(K, per::Holder<10, 240, 5>)
// family 0x0a786f0 _ZNSt3__110shared_ptrIN3per7FlaggedEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Flagged, per::Flagged)
// family 0x0a5a820 _ZNSt3__110shared_ptrIN3per8SwitchedEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Switched, per::Switched)
// family 0x0ae95c0 _ZNSt3__110shared_ptrIN3per7DoubledEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
MAKE(Doubled, per::Doubled)
