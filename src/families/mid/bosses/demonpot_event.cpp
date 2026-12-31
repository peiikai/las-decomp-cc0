// The pot of the boss "PotDemon" gets its part for the event. Names are guesses; the texts are from the game.
// build: lto
#define BOSS demonpot
#include "actor/BossEvent.h"

namespace per { namespace demonpot {
struct Boss : Node {
    __attribute__((used)) void setUpEvent() noexcept;
    char _88[0x130 - 0x88];
    char mPlace[0xee0];                                             // 0x130
    char mMore[0x1648 - 0x1010];                                    // 0x1010
    std::shared_ptr<Talker> mTalker;                                // 0x1648
};

// family 0x06025f0 _ZN3per8demonpot4Boss10setUpEventEv
void Boss::setUpEvent() noexcept {
    static const ShortText cName("PotDemonPot");
    mTalker = appendTalker(this, NAME("DemonPot:EventCharComp"), cName, mPlace, mMore);
}
}}
