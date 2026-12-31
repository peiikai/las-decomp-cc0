// build: lto
// The constructors of the player's states. Each state keeps a list of its ways out; a way out has a list of tests. Names are guesses.
#include "actor/std.h"
#include "nn/Vector3f.h"
#include <functional>
#include <vector>
#define KEEP __attribute__((used))
namespace player {
struct Player;
typedef std::function<bool(Player&)> Test;
struct WayOut {                                                     // table 0x1c1b3d0
    WayOut(unsigned char next = 0) : mNext(next) {}
    virtual ~WayOut() {}                                            // 0x0d8d440
    unsigned char mNext;                                            // 0x08: number of the state behind it, 0xff: chosen on the way
    void add(Test test) { mTests.push_back(test); }
    void lead(unsigned char next, Test test) { mNext = next; mTests.push_back(test); }
    std::vector<Test> mTests;                                       // 0x10
};
struct Named { virtual const char* name() const; };
struct Base {
    virtual ~Base();
    virtual void v10();    virtual void v18();    virtual void v20();    virtual void v28();    virtual void v30();    virtual void v38();
    virtual void v40();    virtual void v48();    virtual void v50();    virtual void v58();    virtual void v60();    virtual void v68();
    virtual void v70();    virtual void v78();    virtual void v80();    virtual void v88();    virtual void v90();
};
struct State : Base, Named {
    State(unsigned char kind) : mKind(kind) {}
    ~State() override {}                                            // 0x0d8d8c0
    void add(WayOut* way) noexcept { mWaysOut.push_back(way); }
    std::vector<WayOut*> mWaysOut;                                  // 0x10
    unsigned char mKind;                                            // 0x28
};
inline Base::~Base() {}
template <int KIND> struct Simple : State {
    Simple() : State(KIND) {
        mWay.add([](Player&) -> bool { return false; });
        add(&mWay);
    }
    ~Simple() override;
    WayOut mWay;                                                    // 0x30
};
template <int KIND> struct WithFlag : State {
    WithFlag() : State(KIND) {
        mWay.add([this](Player&) -> bool { return mFlag; });
        add(&mWay);
    }
    ~WithFlag() override;
    WayOut mWay;                                                    // 0x30
    bool mFlag = false;                                             // 0x58
};
template <int KIND> struct Led : State {
    Led() : State(KIND) {
        mWay.lead(0, [this](Player&) -> bool { return mFlag; });
        add(&mWay);
    }
    ~Led() override;
    WayOut mWay;                                                    // 0x30
    bool mFlag = false;                                             // 0x58
};
struct Aimed : State {
    Aimed() : State(0x18) {
        mWay.add([](Player&) -> bool { return true; });
        add(&mWay);
    }
    ~Aimed() override;
    WayOut mWay;                                                    // 0x30
    nn::util::Vector3f mTarget = nn::util::Vector3f::ConstantZero;  // 0x60
    bool mIsSet = false;                                            // 0x70
};
struct Timed : State {
    Timed() : State(0x14) {
        mWay.add([this](Player&) -> bool { return m70 != 0; });
        add(&mWay);
    }
    ~Timed() override;
    WayOut mWay;                                                    // 0x30
    int m58 = 0;
    char _5c[0x14];
    float m70 = 0;
    bool m74 = false, m75 = false, m76 = false;
};
template <class T> KEEP void make(void* p) { new (p) T; }
typedef std::function<unsigned char(Player&)> Choice;
struct Junction : WayOut {                                          // a way out that also says where it leads, table 0x1c1b3f8
    Junction() : WayOut(0xff) {}
    ~Junction() override {}                                         // 0x0d285d0
    void setChoice(Choice choice) { mChoice = choice; }
    Choice mChoice;                                                 // 0x30
};
template <int KIND> struct Forked : State {
    Forked() : State(KIND) {
        mWay.setChoice([](Player&) -> unsigned char { return 0; });
        mWay.add([](Player&) -> bool { return true; });
        add(&mWay);
    }
    ~Forked() override;
    Junction mWay;                                                  // 0x30
};
struct Falling : State {
    Falling() : State(0x10) {
        mWay.setChoice([](Player&) -> unsigned char { return 0; });
        mWay.add([this](Player&) -> bool { return mc0; });
        add(&mWay);
    }
    ~Falling() override;
    Junction mWay;                                                  // 0x30
    char _90[0x20];
    long mb0 = 0, mb8 = 0;
    bool mc0 = false, mc1 = false, mc2 = false;
};
struct Climbing : State {
    Climbing() : State(0x11) {
        mWay.setChoice([this](Player&) -> unsigned char { return m90; });
        mWay.add([](Player&) -> bool { return true; });
        add(&mWay);
    }
    ~Climbing() override;
    Junction mWay;                                                  // 0x30
    bool m90 = false;
};
template <class T> KEEP void makeTwo(T* p) { new (p) T; new (p + 1) T; }
template void makeTwo(Simple<0x23>*); template void makeTwo(Simple<6>*); template void makeTwo(Simple<4>*); template void makeTwo(Simple<0x1d>*);
template void makeTwo(Led<0xd>*); template void makeTwo(WithFlag<5>*); template void makeTwo(Aimed*); template void makeTwo(Timed*);
template void makeTwo(Forked<0x1f>*); template void makeTwo(Forked<0x13>*); template void makeTwo(Falling*); template void makeTwo(Climbing*);
}
// family 0x0dacee0 _ZN6player6SimpleILi35EEC2Ev
// family 0x0dd9010 _ZN6player6SimpleILi6EEC2Ev
// family 0x0de6f90 _ZN6player6SimpleILi4EEC2Ev
// family 0x0de8980 _ZN6player6SimpleILi29EEC2Ev
// family 0x0dd2460 _ZN6player3LedILi13EEC2Ev
// family 0x0dd7d50 _ZN6player8WithFlagILi5EEC2Ev
// family 0x0d990d0 _ZN6player5AimedC2Ev
// OPEN 0x0de73e0 _ZN6player5TimedC2Ev
// OPEN 0x0d8d5d0 _ZNSt3__16vectorINS_8functionIFbRN6player6PlayerEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x0d28640 _ZNSt3__113__vector_baseINS_8functionIFbRN6player6PlayerEEEENS_9allocatorIS6_EEED2Ev
// family 0x0db6e00 _ZN6player6ForkedILi31EEC2Ev
// family 0x0dd93c0 _ZN6player6ForkedILi19EEC2Ev
// family 0x0dd43b0 _ZN6player7FallingC2Ev
// family 0x0de5360 _ZN6player8ClimbingC2Ev
