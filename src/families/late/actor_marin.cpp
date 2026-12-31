// Set-up of NpcMarin: her model, what she needs to find her way, and what she does when the player does something. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#include "ui/Steps.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace field {
struct Held49;
struct MarinMore49 { MarinMore49() {} void* _0[6] = {}; std::shared_ptr<Held49> mHeld; bool _40 = false; void* _48; };
TEXT(49, "Npc", "NpcMarin")
template <int K> struct Arg49 {};
template <int K> using Fn49 = std::function<void(Arg49<K>)>;
USED void exchange49(Fn49<1>& a, Fn49<1>& b, Fn49<2>& c, Fn49<2>& d) { a.swap(b); c.swap(d); }      // so that swap stays a function of its own
struct AgentEvents49 {
    void onStart(const Fn49<0>& f) { mOnStart = f; }
    void onEnd(const Fn49<0>& f) { mOnEnd = f; }
    void onMove(const Fn49<1>& f) { mOnMove = f; }
    void onStop(const Fn49<2>& f) { mOnStop = f; }
    Fn49<0> mOnStart, mOnEnd;                                       // 0x00, 0x30
    Fn49<1> mOnMove;                                                // 0x60
    Fn49<2> mOnStop;                                                // 0x90
};
struct Agent49 {                                                    // how she walks
    void init() noexcept;                                                    // 0x0918d30
    float mRadius, mHeight, mSpeed;
    AgentEvents49 mEvents;                                          // 0x10
};
struct Tested49 : Any<49> {};                                       // stands for the class of the pointer that is tested
struct NavMesh49 : Tested49 {};
void navInto49(NOESCAPE std::shared_ptr<NavMesh49>* out, Node* parent, NOESCAPE const Name& name, const Agent49& agent);
MAKER std::shared_ptr<NavMesh49> addNav49(Node* parent, const Name& name, const Agent49& agent) { std::shared_ptr<NavMesh49> made; navInto49(&made, parent, name, agent); return made; }      // 0x0938070
template <int K> struct Heard49 {};
template <int K> struct Listeners49 { virtual ~Listeners49(); virtual void v2(); virtual void v3(); virtual int add(const std::function<void(Heard49<K>)>& f); };
template <int K> struct Event49 { void* _0; Listeners49<K>* mListeners; int add(const std::function<void(Heard49<K>)>& f) { return mListeners->add(f); } };
struct Seen49 : Object {};                                          // as Tested49
struct Player49 : Seen49 {
    char _48[0x1cd0 - 0x48];
    Event49<0> mOnFirst;                                            // 0x1cd0
    char _1ce0[0x1d80 - 0x1ce0];
    Event49<1> mOnSecond;                                           // 0x1d80
    char _1d90[0x1dd8 - 0x1d90];
    Event49<1> mOnThird;                                            // 0x1dd8
};
struct Place49 { void* mData; };
struct Players49 {                                                  // PlayerManager
    Players49();                                                    // 0x0007370
    static void destroy(Players49* p);                              // 0x001bcf0
    static Players49& instance() {
        if (!sInstance) {
            sInstance.reset(new Players49);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    std::shared_ptr<Player49> player() const { return mPlayer; }
    char _0[0x4a8];
    void* mWorld;                                                   // 0x4a8
    char _4b0[8];
    std::shared_ptr<Player49> mPlayer;                              // 0x4b8
    char _4c8[0x1f8];
    static std::unique_ptr<Players49, void (*)(Players49*)> sInstance;      // 0x1c97188
};
void placeInto49(NOESCAPE std::shared_ptr<Place49>* out, void* world);
MAKER std::shared_ptr<Place49> placeOf49(void* world) { std::shared_ptr<Place49> made; placeInto49(&made, world); return made; }     // 0x001b730
template <int K, class T> inline bool isThere49(std::shared_ptr<T> p) { return p && !(p->mFlags & ObjectFlags::cDead); }
inline void setActive49(Node* p, bool on) noexcept {                 // bit 0: the object itself is on
    bool was = active<49>(p);
    if (on) p->mFlags |= 1;
    else p->mFlags &= ~1;
    if (was != active<49>(p)) p->v10();
}
void called49(int, void*);
struct Marin49 : Self<49> {
    void setUp();
    void addAgent();
    float speed() noexcept;                                                  // 0x09e7040
    void enterIdle(int); void updateIdle(); void leaveIdle(int); void enterWalk(int); void updateWalk(); void leaveWalk(int); void enterJump(int); void updateJump(); void enterFall(int); void updateFall(); void leaveFall(int); void enterAbyss(int); void updateAbyss(); void leaveAbyss(int); void enterAbyssJump(int); void updateAbyssJump(); void leaveAbyssJump(int); void enterLand(int); void updateLand(); void leaveLand(int); void enterExciting(int); void updateExciting(); void leaveExciting(int); void enterEvent(int); void updateEvent(); void leaveEvent(int); void enterLadderUpSt(int); void updateLadderUpSt(); void leaveLadderUpSt(int); void enterLadderDownSt(int); void updateLadderDownSt(); void leaveLadderDownSt(int); void enterLadderMove(int); void updateLadderMove(); void leaveLadderMove(int); void enterLadderUpEd(int); void updateLadderUpEd(); void leaveLadderUpEd(int); void enterLadderDownEd(int); void updateLadderDownEd(); void leaveLadderDownEd(int);
    void* _2a8;
    std::shared_ptr<Held<49>> mPart;                   // 0x2b0
    std::shared_ptr<NavMesh49> mNav;                                // 0x2c0
    char _2d0[0x10];
    int mSecond, mThird;                                            // 0x2e0
    char _2e8[8];
    ui::Steps<Marin49, 14> mSteps;                                  // 0x2f0
    char _660[0x71];
    bool mAlways;                                                   // 0x6d1, guess
    char _6d2[0xe];
    int mFirst;                                                     // 0x6e0
};
namespace {
struct Start49 { Marin49* mThis; void operator()(Arg49<0>) const { called49(0, mThis); } }; struct End49 { Marin49* mThis; void operator()(Arg49<0>) const { called49(1, mThis); } };
struct Move49 { Marin49* mThis; void operator()(Arg49<1>) const { called49(2, mThis); } }; struct Stop49 { void operator()(Arg49<2>) const { called49(3, nullptr); } };
struct First49 { std::shared_ptr<Self<49>> mSelf; void operator()(Heard49<0>) const { called49(4, mSelf.get()); } };
struct Second49 { Marin49* mThis; void operator()(Heard49<1>) const { called49(5, mThis); } }; struct Third49 { Marin49* mThis; void operator()(Heard49<1>) const { called49(6, mThis); } };
}
inline void Marin49::addAgent() {
    if (std::shared_ptr<Place49> place = placeOf49(Players49::instance().mWorld)) {
        Agent49 agent; agent.init();
        agent.mRadius = 0.65f;
        agent.mHeight = 4.85f;
        agent.mSpeed = speed();
        agent.mEvents.onStart(Start49{this});
        agent.mEvents.onEnd(End49{this});
        agent.mEvents.onMove(Move49{this});
        agent.mEvents.onStop(Stop49());
        mNav = addNav49(this, Name("NavMeshAgent", 12), agent);
        if (!isThere49<0, Tested49>(mNav)) {}                       // asked this way round: tbz
        else setActive49(mNav.get(), false);
    }
}
// family 0x09e14f0 _ZN5field7Marin495setUpEv
USED void Marin49::setUp() {
    std::shared_ptr<Self<49>> self = selfOf<Self<49>>(weak_from());
    if (mOptions[0].isNumber()) mAlways = mOptions[0].mValue == 0x7fffffff;
    std::shared_ptr<Init<49>> init = addDeferredInit<49>(this, Name("DeferredInit", 12));
    mPart = addHere<49, Comp<49, MarinMore49>>(this, Text<49>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    addAgent();
    std::shared_ptr<Player49> player = Players49::instance().player();
    if (isThere49<1, Seen49>(player)) {
        mFirst = player->mOnFirst.add(First49{self});
        mSecond = player->mOnSecond.add(Second49{this});
        mThird = player->mOnThird.add(Third49{this});
    }
    mSteps.setOwner(this);
    mSteps.set(0, "Idle", &Marin49::enterIdle, &Marin49::updateIdle, &Marin49::leaveIdle);
    mSteps.set(1, "Walk", &Marin49::enterWalk, &Marin49::updateWalk, &Marin49::leaveWalk);
    mSteps.set(2, "Jump", &Marin49::enterJump, &Marin49::updateJump, nullptr);
    mSteps.set(3, "Fall", &Marin49::enterFall, &Marin49::updateFall, &Marin49::leaveFall);
    mSteps.set(4, "Abyss", &Marin49::enterAbyss, &Marin49::updateAbyss, &Marin49::leaveAbyss);
    mSteps.set(5, "AbyssJump", &Marin49::enterAbyssJump, &Marin49::updateAbyssJump, &Marin49::leaveAbyssJump);
    mSteps.set(6, "Land", &Marin49::enterLand, &Marin49::updateLand, &Marin49::leaveLand);
    mSteps.set(7, "Exciting", &Marin49::enterExciting, &Marin49::updateExciting, &Marin49::leaveExciting);
    mSteps.set(8, "Event", &Marin49::enterEvent, &Marin49::updateEvent, &Marin49::leaveEvent);
    mSteps.set(9, "LadderUpSt", &Marin49::enterLadderUpSt, &Marin49::updateLadderUpSt, &Marin49::leaveLadderUpSt);
    mSteps.set(10, "LadderDownSt", &Marin49::enterLadderDownSt, &Marin49::updateLadderDownSt, &Marin49::leaveLadderDownSt);
    mSteps.set(11, "LadderMove", &Marin49::enterLadderMove, &Marin49::updateLadderMove, &Marin49::leaveLadderMove);
    mSteps.set(12, "LadderUpEd", &Marin49::enterLadderUpEd, &Marin49::updateLadderUpEd, &Marin49::leaveLadderUpEd);
    mSteps.set(13, "LadderDownEd", &Marin49::enterLadderDownEd, &Marin49::updateLadderDownEd, &Marin49::leaveLadderDownEd);
    mSteps.begin(0);
    After<Loaded<49>>::end(Place<49>::loading(mPart.get()), Start<49>{self, init});
}
}
