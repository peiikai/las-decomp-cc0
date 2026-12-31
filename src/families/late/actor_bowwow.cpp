// Set-up of NpcBowWow: his model, whether he is tame, the player's movement that he follows, and what he does. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#include "ui/Steps.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace field {
struct Link19 { ~Link19(); };
struct Chain19 { void* _0[10] = {}; std::unique_ptr<Link19> mLink; void* _58[3] = {}; float _70 = 1.0f; void* _78 = nullptr; };                 // guess
TEXT(19, "Npc", "NpcBowWow")
template <int K> struct Heard19 {};
template <int K> struct Listeners19 { virtual ~Listeners19(); virtual void v2(); virtual void v3(); virtual int add(const std::function<void(Heard19<K>)>& f); };
template <int K> struct Event19 { void* _0; Listeners19<K>* mListeners; int add(const std::function<void(Heard19<K>)>& f) { return mListeners->add(f); } };
struct Move19;
struct Player19 : Object {
    char _48[0x80 - 0x48];
    std::shared_ptr<Move19> mMove;                                  // 0x80
    char _90[0x1d80 - 0x90];
    Event19<1> mOnFirst;                                            // 0x1d80
    char _1d90[0x1dd8 - 0x1d90];
    Event19<1> mOnSecond;                                           // 0x1dd8
};
struct Players19 {                                                  // PlayerManager
    Players19();                                                    // 0x0007370
    static void destroy(Players19* p);                              // 0x001bcf0
    static Players19& instance() {
        if (!sInstance) {
            sInstance.reset(new Players19);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    std::shared_ptr<Player19> player() const { return mPlayer; }
    char _0[0x4b8];
    std::shared_ptr<Player19> mPlayer;                              // 0x4b8
    char _4c8[0x1f8];
    static std::unique_ptr<Players19, void (*)(Players19*)> sInstance;      // 0x1c97188
};
struct Facts19 {                                                    // answers questions about the story by name
    static Facts19& instance() {
        if (!sInstance) sInstance = new Facts19();
        return *sInstance;
    }
    bool is(NOESCAPE const Name& name, Node* asker);                // 0x0f9dd40
    void* _0 = nullptr; void* _8 = nullptr;
    static Facts19* sInstance;                                      // 0x1cc3b88
};
struct Observer19 : Any<19> {};
void observerInto19(NOESCAPE std::shared_ptr<Observer19>* out, Node* parent, NOESCAPE const Name& name, std::shared_ptr<Move19> move);
MAKER std::shared_ptr<Observer19> addObserver19(Node* parent, const Name& name, const std::shared_ptr<Move19>& move) { std::shared_ptr<Observer19> made; observerInto19(&made, parent, name, move); return made; }      // 0x092aed0
inline bool isThere19(std::shared_ptr<Player19> p) { return p && !(p->mFlags & ObjectFlags::cDead); }
void called19(int, void*);
struct BowWow19 : Self<19> {
    void setUp();
    void prepare() noexcept;                                        // 0x092a7f0
    void enterIdle(int); void updateIdle(); void enterWalk(int); void updateWalk(); void leaveWalk(int); void enterPreAttack(int); void updatePreAttack(); void enterAttack(int); void updateAttack(); void leaveAttack(int); void enterPostAttack(int); void updatePostAttack(); void enterCrash(int); void updateCrash(); void enterFind(int); void updateFind(); void enterBark(int); void updateBark(); void enterGlad(int); void updateGlad(); void enterJump(int); void updateJump(); void enterFall(int); void updateFall(); void enterLand(int); void updateLand(); void leaveLand(int); void enterAbyssJump(int); void updateAbyssJump(); void enterLadderJump(int); void updateLadderJump(); void leaveLadderJump(int); void enterEvent(int); void updateEvent();
    void* _2a8;
    std::shared_ptr<Held<19>> mPart;                       // 0x2b0
    char _2c0[0x30];
    std::shared_ptr<Observer19> mObserver;                          // 0x2f0
    char _300[0x310];
    ui::Steps<BowWow19, 15> mSteps;                                 // 0x610
    char _9b0[0xa0];
    int mFirst, mSecond;                                            // 0xa50
    char _a58[0x11];
    bool mAlways;                                                   // 0xa69, guess
    char _a6a[4];
    bool mTame;                                                     // 0xa6e
};
namespace {
struct First19 { BowWow19* mThis; void operator()(Heard19<1>) const { called19(0, mThis); } }; struct Second19 { BowWow19* mThis; void operator()(Heard19<1>) const { called19(1, mThis); } };
}
// family 0x0924940 _ZN5field8BowWow195setUpEv
USED void BowWow19::setUp() {
    std::shared_ptr<Self<19>> self = selfOf<Self<19>>(weak_from());
    if (mOptions[0].isNumber()) mAlways = mOptions[0].mValue == 0x7fffffff;
    mTame = Facts19::instance().is(Name("BowWowTamed", 11), this);
    std::shared_ptr<Init<19>> init = addDeferredInit<19>(this, Name("DeferredInit", 12));
    mPart = addHere<19, Comp<19, Chain19>>(this, Text<19>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    prepare();
    std::shared_ptr<Player19> player = Players19::instance().player();
    if (isThere19(player)) {
        mObserver = addObserver19(this, Name("VelocityObserver", 16), std::shared_ptr<Move19>(player->mMove));
        mFirst = player->mOnFirst.add(First19{this});
        mSecond = player->mOnSecond.add(Second19{this});
    }
    mSteps.setOwner(this);
    mSteps.set(0, "Idle", &BowWow19::enterIdle, &BowWow19::updateIdle, nullptr);
    mSteps.set(1, "Walk", &BowWow19::enterWalk, &BowWow19::updateWalk, &BowWow19::leaveWalk);
    mSteps.set(2, "PreAttack", &BowWow19::enterPreAttack, &BowWow19::updatePreAttack, nullptr);
    mSteps.set(3, "Attack", &BowWow19::enterAttack, &BowWow19::updateAttack, &BowWow19::leaveAttack);
    mSteps.set(4, "PostAttack", &BowWow19::enterPostAttack, &BowWow19::updatePostAttack, nullptr);
    mSteps.set(5, "Crash", &BowWow19::enterCrash, &BowWow19::updateCrash, nullptr);
    mSteps.set(6, "Find", &BowWow19::enterFind, &BowWow19::updateFind, nullptr);
    mSteps.set(7, "Bark", &BowWow19::enterBark, &BowWow19::updateBark, nullptr);
    mSteps.set(8, "Glad", &BowWow19::enterGlad, &BowWow19::updateGlad, nullptr);
    mSteps.set(9, "Jump", &BowWow19::enterJump, &BowWow19::updateJump, nullptr);
    mSteps.set(10, "Fall", &BowWow19::enterFall, &BowWow19::updateFall, nullptr);
    mSteps.set(11, "Land", &BowWow19::enterLand, &BowWow19::updateLand, &BowWow19::leaveLand);
    mSteps.set(12, "AbyssJump", &BowWow19::enterAbyssJump, &BowWow19::updateAbyssJump, nullptr);
    mSteps.set(13, "LadderJump", &BowWow19::enterLadderJump, &BowWow19::updateLadderJump, &BowWow19::leaveLadderJump);
    mSteps.set(14, "Event", &BowWow19::enterEvent, &BowWow19::updateEvent, nullptr);
    mSteps.begin(0);
    After<Loaded<19>>::end(Place<19>::loading(mPart.get()), Start<19>{self, init});
}
}
