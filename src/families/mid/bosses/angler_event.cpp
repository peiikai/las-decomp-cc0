// The event (cutscene) of the boss "Angler". Names are guesses; the texts are from the game.
// build: lto
#define BOSS angler
#include "actor/BossEvent.h"

namespace per { namespace angler {
void started(Me self); void ended(Me self); void left(Me self); void dead(Me self);
struct Boss : Node {
    __attribute__((used)) void setUpEvent(Me self) noexcept;
    char _88[0x130 - 0x88];
    char mPlace[0xef0];                                             // 0x130
    char mMore[0x1560 - 0x1020];                                    // 0x1020
    std::shared_ptr<Event> mEvent;                                  // 0x1560
};

// family 0x0192d70 _ZN3per6angler4Boss10setUpEventERKNSt3__18weak_ptrIS1_EE
void Boss::setUpEvent(Me self) noexcept {
    static const ShortText cName("Angler");
    std::shared_ptr<Talker> talker = appendTalker(this, NAME("Angler:EventCharComp"), cName, mPlace, mMore);
    std::shared_ptr<Owner> owner = sharedFrom<Owner>(weak_from());
    mEvent = makeEvent();
    mEvent->prepare(owner, cName, talker);
    {
        auto start = CALL(started);
        mEvent->add(NAME("AnglerStart"), nullptr, start);
        mEvent->add(NAME("AnglerSkip"), nullptr, start);
    }
    {
        auto first = CALL(ended);
        auto second = CALL(left);
        mEvent->add(NAME("AnglerEnd"), first, second);
    }
    mEvent->setOnDead([self](Called&) { dead(self); });
    mEvent->open();
}
}}
