// Set-up of a bird that can be carried (NpcCucco, a guess): it hears when it is lifted and thrown. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#include "ui/Steps.h"
#define USED __attribute__((used))

KEPT_POINTER(field::Part<57>)
// ---- one number for each function
namespace field {
struct Lift57 {}; struct Ask57 {};
struct Listeners57 { virtual ~Listeners57(); virtual void v2(); virtual void v3(); virtual int add(const std::function<void(Lift57)>& f); };
struct Event57 { void* _0; Listeners57* mListeners; int add(const std::function<void(Lift57)>& f) { return mListeners->add(f); } };
struct Carry57 {
    void setCanLift(std::function<void(Ask57)> f) { mCanLift = f; }
    char _0[0x70];
    Event57 mOnLift;                                                // 0x70, the names are guesses
    char _80[0x48];
    Event57 mOnCarry;                                               // 0xc8
    char _d8[0x48];
    Event57 mOnPut;                                                 // 0x120
    char _130[0x48];
    Event57 mOnThrow;                                               // 0x178
    char _188[0x48];
    Event57 mOnLand;                                                // 0x1d0
    char _1e0[0x40];
    std::function<void(Ask57)> mCanLift;                                 // 0x220, guess
    char _250[0x41];
    bool mFirst, mSecond;                                           // 0x291
};
void carryInto57(NOESCAPE std::shared_ptr<Carry57>* out, Node* parent, NOESCAPE const Name& name);
MAKER std::shared_ptr<Carry57> addCarry57(Node* parent, const Name& name) { std::shared_ptr<Carry57> made; carryInto57(&made, parent, name); return made; }      // 0x0602f70
void called57(int, void*);
struct Bird57 : Self<57> {
    void setUp();
    void onLift(const std::function<void(Lift57)>& f) { mCarry->mOnLift.add(f); }
    void onCarry(const std::function<void(Lift57)>& f) { mCarry->mOnCarry.add(f); }
    void onPut(const std::function<void(Lift57)>& f) { mCarry->mOnPut.add(f); }
    void onThrow(const std::function<void(Lift57)>& f) { mCarry->mOnThrow.add(f); }
    void onLand(const std::function<void(Lift57)>& f) { mCarry->mOnLand.add(f); }
    void prepare() noexcept;                                        // 0x0998ae0
    void enterWalk(int); void updateWalk(); void enterJump(int); void updateJump(); void leaveJump(int); void enterFlying(int); void updateFlying(); void leaveFlying(int); void enterFall(int); void updateFall(); void leaveFall(int); void enterLand(int); void updateLand(); void leaveLand(int); void enterCarried(int); void updateCarried(); void leaveCarried(int); void enterThrown(int); void updateThrown(); void leaveThrown(int); void enterThrown2(int); void updateThrown2(); void leaveThrown2(int); void enterRelief(int); void updateRelief(); void leaveRelief(int); void enterRelief2(int); void updateRelief2(); void leaveRelief2(int); void enterEvent(int); void updateEvent(); void leaveEvent(int);
    void* _2a8;
    std::shared_ptr<Part<57>> mPart;                                // 0x2b0
    std::shared_ptr<Carry57> mCarry;                                // 0x2c0
    char _2d0[0x10];
    ui::Steps<Bird57, 11> mSteps;                                   // 0x2e0
    char _5a0[0x4d];
    bool mFirst, mSecond;                                           // 0x5ed
};
namespace {
struct Lifted57 { Bird57* mThis; void operator()(Lift57) const { called57(0, mThis); } }; struct Carried57 { Bird57* mThis; void operator()(Lift57) const { called57(1, mThis); } };
struct Put57 { Bird57* mThis; void operator()(Lift57) const { called57(2, mThis); } }; struct Thrown57 { Bird57* mThis; void operator()(Lift57) const { called57(3, mThis); } };
struct Landed57 { Bird57* mThis; void operator()(Lift57) const { called57(4, mThis); } }; struct Can57 { Bird57* mThis; void operator()(Ask57) const { called57(5, mThis); } };
}
// family 0x0994570 _ZN5field6Bird575setUpEv
USED void Bird57::setUp() {
    if (mOptions[0].isNumber()) {
        mFirst = mOptions[0].mValue == 0x7fffffff;
        mSecond = mOptions[0].mValue == 0x7ffffffe;
    }
    std::shared_ptr<Init<57>> init = addDeferredInit<57>(this, Name("DeferredInit", 12));
    mCarry = addCarry57(this, Name("Carryable", 9));
    mCarry->mFirst = false;
    mCarry->mSecond = false;
    onLift(Lifted57{this});
    onCarry(Carried57{this});
    onPut(Put57{this});
    onThrow(Thrown57{this});
    onLand(Landed57{this});
    mCarry->setCanLift(Can57{this});
    mPart = addPart<Part<57>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    prepare();
    mSteps.setOwner(this);
    mSteps.set(0, "Walk", &Bird57::enterWalk, &Bird57::updateWalk, nullptr);
    mSteps.set(1, "Jump", &Bird57::enterJump, &Bird57::updateJump, &Bird57::leaveJump);
    mSteps.set(2, "Flying", &Bird57::enterFlying, &Bird57::updateFlying, &Bird57::leaveFlying);
    mSteps.set(3, "Fall", &Bird57::enterFall, &Bird57::updateFall, &Bird57::leaveFall);
    mSteps.set(4, "Land", &Bird57::enterLand, &Bird57::updateLand, &Bird57::leaveLand);
    mSteps.set(5, "Carried", &Bird57::enterCarried, &Bird57::updateCarried, &Bird57::leaveCarried);
    mSteps.set(6, "Thrown", &Bird57::enterThrown, &Bird57::updateThrown, &Bird57::leaveThrown);
    mSteps.set(7, "Thrown2", &Bird57::enterThrown2, &Bird57::updateThrown2, &Bird57::leaveThrown2);
    mSteps.set(8, "Relief", &Bird57::enterRelief, &Bird57::updateRelief, &Bird57::leaveRelief);
    mSteps.set(9, "Relief2", &Bird57::enterRelief2, &Bird57::updateRelief2, &Bird57::leaveRelief2);
    mSteps.set(10, "Event", &Bird57::enterEvent, &Bird57::updateEvent, &Bird57::leaveEvent);
    mSteps.begin(0);
    After<Loaded<57>>::end(mPart->mLoading, Ready<57>{init});
}
}
