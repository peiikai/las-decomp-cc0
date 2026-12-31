// The event (cutscene) of the boss "PotDemon". Names are guesses; the texts are from the game.
// build: lto
#define BOSS potdemon
#include "actor/BossEvent.h"

namespace per { namespace potdemon {
void started(Me self); void stopped(Me self); void saved(Me self); void broken(Me self); void dead(Me self);
bool isFirst(Me self); bool isSecond(Me self); void begins(Me self, const OnBegin& before, Began& info);
// A lambda in the game; with a name its two functions can be left to the game: the function made from it (0x05ebcd0) and swap (0x016bc80).
struct BeginsAfter {
    std::weak_ptr<Boss> mSelf; OnBegin mBefore;
    void operator()(Began& info) const { begins(mSelf, mBefore, info); }
};
}}
template <> template <> std::function<void(per::potdemon::Began&)>::function(per::potdemon::BeginsAfter);
template <> void std::function<void(per::potdemon::Began&)>::swap(std::function<void(per::potdemon::Began&)>&) noexcept;
namespace per { namespace potdemon {
// The game works out the address of this member twice, once to read it and once to set it. So the two places see it in different ways.
struct TalkerRead { char _0[0x400]; OnBegin mOnStart; };
struct TalkerSet { Object mObject; char _48[0x400 - sizeof(Object)]; OnBegin mOnStart; void setOnStart(const OnBegin& f) { mOnStart = f; } };
struct Boss : Node {
    __attribute__((used)) void setUpEvent(Me self) noexcept;
    char _88[0x130 - 0x88];
    char mPlace[0xef0];                                             // 0x130
    char mMore[0x1be8 - 0x1020];                                    // 0x1020
    std::shared_ptr<Event> mEvent;                                  // 0x1be8
};

// family 0x05e4a90 _ZN3per8potdemon4Boss10setUpEventERKNSt3__18weak_ptrIS1_EE
void Boss::setUpEvent(Me self) noexcept {
    static const ShortText cName("PotDemonKing");
    std::shared_ptr<Talker> talker = appendTalker(this, NAME("PotDemon:EventCharComp"), cName, mPlace, mMore);
    Talker* const made = talker.get();
    ask(made, [self](Began&) { return isFirst(self); }, [self](Began&) { return isSecond(self); });
    std::shared_ptr<Owner> owner = sharedFrom<Owner>(weak_from());
    mEvent = makeEvent();
    mEvent->prepare(owner, cName, talker);
    {
        auto start = CALL(started);
        mEvent->add(NAME("PotDemonStart"), nullptr, start);
        mEvent->add(NAME("PotDemonSkip"), nullptr, start);
    }
    {
        auto end = CALL(stopped);
        mEvent->add(NAME("PotDemonNoMove"), nullptr, end);
    }
    {
        auto end = CALL(saved);
        mEvent->add(NAME("PotDemonNoDamage"), nullptr, end);
    }
    {
        auto end = CALL(broken);
        mEvent->add(NAME("PotDemonBreak"), nullptr, end);
    }
    mEvent->add(NAME("PotDemonEnd"), nullptr, nullptr);
    mEvent->setOnDead([self](Called&) { dead(self); });
    mEvent->open();
    OnBegin before = reinterpret_cast<const TalkerRead*>(made)->mOnStart;
    reinterpret_cast<TalkerSet*>(made)->setOnStart(BeginsAfter{self, before});
}
}}
