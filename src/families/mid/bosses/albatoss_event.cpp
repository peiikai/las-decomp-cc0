// The event (cutscene) of the boss "Albatoss". Names are guesses; the texts are from the game.
// build: lto
#define BOSS albatoss
#include "actor/BossEvent.h"

namespace per { namespace albatoss {
void started(Me self); void dead(Me self);
struct Boss : Node {
    __attribute__((used)) void setUpEvent(Me self) noexcept;
    char _88[0x130 - 0x88];
    char mPlace[0xf00];                                             // 0x130
    char mMore[0x14d8 - 0x1030];                                    // 0x1030
    std::shared_ptr<Event> mEvent;                                  // 0x14d8
};

// family 0x0167030 _ZN3per8albatoss4Boss10setUpEventERKNSt3__18weak_ptrIS1_EE
void Boss::setUpEvent(Me self) noexcept {
    static const ShortText cName("Albatoss");
    static const ShortText cLabel("PiccoloMaster");
    std::shared_ptr<Talker> talker = appendTalker(this, NAME("Albatoss:EventCharComp"), cName, mPlace, mMore);
    std::shared_ptr<Owner> owner = sharedFrom<Owner>(weak_from());
    mEvent = makeEvent();
    mEvent->prepare(owner, cName, cLabel, talker);
    {
        auto start = CALL(started);
        mEvent->add(NAME("AlbatossStart"), nullptr, start);
        mEvent->add(NAME("AlbatossSkip"), nullptr, start);
    }
    mEvent->add(NAME("AlbatossEnd"), nullptr, nullptr);
    mEvent->setOnDead([self](Called&) { dead(self); });
    mEvent->open();
}
}}
