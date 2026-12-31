// Chamber dungeon and amiibo queries and actions.
#include "game/PanelDungeon.h"
#include "event/EventArgs.h"

namespace event {

// 0x0811700 _ZN5event16ResultAmiiboGiftERKNS_8QueryArgE
int ResultAmiiboGift(const QueryArg&) {
    PanelDungeonManager::instance();
    return getAmiiboGiftResult();
}

// 0x0811960 _ZN5event22CheckSpecialAmiiboGiftERKNS_8QueryArgE
int CheckSpecialAmiiboGift(const QueryArg&) {
    PanelDungeonManager::instance();
    return isSpecialAmiiboGift();
}

// 0x0811600 _ZN5event16CheckRetryReasonERKNS_8QueryArgE
int CheckRetryReason(const QueryArg&) { return PanelDungeonManager::instance().mRetryReason; }

// 0x0811ba0 _ZN5event17CheckPanelDungeonERKNS_8QueryArgE
int CheckPanelDungeon(const QueryArg&) { return PanelDungeonManager::instance().mIsActive != 0; }

// 0x07f24f0 _ZN5event18CheckPanelAddStoneERKNS_8QueryArgE
int CheckPanelAddStone(const QueryArg& arg) {
    int index = arg.params().getInt("index");
    PanelDungeonManager::instance();
    return canAddStone(index);
}

struct EndAdventure { ActionResult operator()(const ActionArg&) const; };
// 0x0812390 _ZNK5event12EndAdventureclERKNS_9ActionArgE
ActionResult EndAdventure::operator()(const ActionArg&) const {
    endAdventure(&PanelDungeonManager::instance());
    return {};
}

}  // namespace event
