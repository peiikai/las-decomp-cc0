// What happens when an enemy is gone for good. All names are guesses.
#include "game/GameState.h"
#include "game/Transform.h"
#include "game/World.h"
#include "event/EventActor.h"
#include <algorithm>

class DefeatReward {
public:
    enum { cNoSwitch = 4 };

    virtual void drop(Actor& actor);

    void give(Actor& actor);  // 0x07c7460

    char _08[0x28];
    uint8_t mSwitch;  // 0x30, the switch of the level that the enemy sets, or cNoSwitch
};

// Takes the zone by another type than isAlive() of World.h does: the order of the two releases at the end shows it.
static inline bool isRunning(std::shared_ptr<const Zone> zone) {
    return zone && !(zone->mFlags & 0x40000000);
}

inline void countDefeat() {
    ++gGameData.mClock->mDefeats;
    gGameData.mSave->mDefeatsForPower = std::min(gGameData.mSave->mDefeatsForPower + 1u, 0xffu);
    gGameData.mSave->mDefeatsForAcorn = std::min(gGameData.mSave->mDefeatsForAcorn + 1u, 0xffu);
}

// 0x07c7460 _ZN12DefeatReward4giveER5Actor
void DefeatReward::give(Actor& actor) {
    {
        std::shared_ptr<Zone> zone = World::instance().mZone;
        if (isRunning(zone)) countDefeat();
        if (mSwitch != cNoSwitch) actor.mRecord->setSwitch(mSwitch);
    }
    drop(actor);
}
