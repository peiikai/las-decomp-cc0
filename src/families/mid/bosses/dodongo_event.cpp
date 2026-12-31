// The event (cutscene) of the boss "Dodongo". Names are guesses; the texts are from the game.
// build: lto
#define BOSS dodongo
#include "actor/BossEvent.h"

namespace per { namespace dodongo {
void started(Me self); void dead(Me self);
struct Boss : Node {
    __attribute__((used)) void setUpEvent(Me self) noexcept;
    char _88[0x130 - 0x88];
    char mPlace[0xf28];                                             // 0x130
    char mMore[0x1730 - 0x1058];                                    // 0x1058
    std::shared_ptr<Event> mEvent;                                  // 0x1730
};

// family 0x031dd30 _ZN3per7dodongo4Boss10setUpEventERKNSt3__18weak_ptrIS1_EE
void Boss::setUpEvent(Me self) noexcept {
    static const ShortText cName("Dodongo");
    std::shared_ptr<Talker> talker = appendTalker(this, NAME("Dodongo:EventCharComp"), cName, mPlace, mMore);
    std::shared_ptr<Owner> owner = sharedFrom<Owner>(weak_from());
    mEvent = makeEvent();
    mEvent->prepare(owner, cName, talker);
    {
        auto start = CALL(started);
        mEvent->add(NAME("DodongoStart"), nullptr, start);
    }
    mEvent->add(NAME("DodongoEnd"), nullptr, nullptr);
    mEvent->setOnSeen(onSeen);
    mEvent->setOnDead([self](Called&) { dead(self); });
}
}}
