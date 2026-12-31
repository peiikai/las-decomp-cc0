// Set-up of NpcKiki. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

// ---- one number for each function
namespace field {
struct Kept73;
struct KikiMore73 { std::shared_ptr<Kept73> _0; int _10 = 0; void* _18; };                 // guess
TEXT(73, "Npc", "NpcKiki")
struct Kiki73 : Self<73> {
    std::shared_ptr<Comp<73, KikiMore73>> mPart;                      // 0x2a8
    char _2b8[0x58];
    ui::Steps<Kiki73, 13> mSteps;                                   // 0x310
    void setUp();
    void enterLoad(int); void updateLoad(); void enterIdle(int); void updateIdle(); void enterLook(int); void updateLook();
    void enterEvent(int); void updateEvent(); void leaveEvent(int); void enterFightIdle(int); void updateFightIdle();
    void enterFightApproach(int); void updateFightApproach(); void leaveFightApproach(int); void enterPreAttack(int); void updatePreAttack();
    void enterAttack(int); void updateAttack(); void enterMoveToHome(int); void updateMoveToHome(); void leaveMoveToHome(int);
    void enterDamage(int); void updateDamage(); void enterEscape1(int); void updateEscape1(); void enterEscapeJump(int); void updateEscapeJump();
    void enterEscape2(int); void updateEscape2();
};
// family 0x09ced50 _ZN5field6Kiki735setUpEv
USED void Kiki73::setUp() {
    std::shared_ptr<Self<73>> self = selfOf<Self<73>>(weak_from());
    std::shared_ptr<Init<73>> init = addDeferredInit<73>(this, Name("DeferredInit", 12));
    mPart = addHere<73, Comp<73, KikiMore73>>(this, Text<73>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<73>>::Ending> loading = Place<73>::loading(mPart.get());
    After<Loaded<73>>::endOf(loading, Begin<73>{self, init});
    mSteps.setOwner(this);
    mSteps.set(0, "Load", &Kiki73::enterLoad, &Kiki73::updateLoad, nullptr);
    mSteps.set(1, "Idle", &Kiki73::enterIdle, &Kiki73::updateIdle, nullptr);
    mSteps.set(2, "Look", &Kiki73::enterLook, &Kiki73::updateLook, nullptr);
    mSteps.set(3, "Event", &Kiki73::enterEvent, &Kiki73::updateEvent, &Kiki73::leaveEvent);
    mSteps.set(4, "FightIdle", &Kiki73::enterFightIdle, &Kiki73::updateFightIdle, nullptr);
    mSteps.set(5, "FightApproach", &Kiki73::enterFightApproach, &Kiki73::updateFightApproach, &Kiki73::leaveFightApproach);
    mSteps.set(6, "PreAttack", &Kiki73::enterPreAttack, &Kiki73::updatePreAttack, nullptr);
    mSteps.set(7, "Attack", &Kiki73::enterAttack, &Kiki73::updateAttack, nullptr);
    mSteps.set(8, "MoveToHome", &Kiki73::enterMoveToHome, &Kiki73::updateMoveToHome, &Kiki73::leaveMoveToHome);
    mSteps.set(9, "Damage", &Kiki73::enterDamage, &Kiki73::updateDamage, nullptr);
    mSteps.set(10, "Escape1", &Kiki73::enterEscape1, &Kiki73::updateEscape1, nullptr);
    mSteps.set(11, "EscapeJump", &Kiki73::enterEscapeJump, &Kiki73::updateEscapeJump, nullptr);
    mSteps.set(12, "Escape2", &Kiki73::enterEscape2, &Kiki73::updateEscape2, nullptr);
    mSteps.begin(0);
}
}
