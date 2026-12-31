// Chamber Dungeon parts that the player has not received yet. All names are guesses.
#include "game/GameState.h"
#include "game/PanelDungeon.h"

static bool isReceived(PanelDungeonInfo info) { return gGameData.mPanelSave->mReceived[info.mIndex]; }

// NON_MATCHING 0x0811a50 _Z13hasNewDungeonv: 40 words, other registers in the loop, as in 0x7ef970
bool hasNewDungeon() {
    const auto& infos = PanelDungeonManager::instance().mInfos;
    for (unsigned i = 0; i < infos.size(); i++)
        if (!isReceived(infos[i])) return true;
    return false;
}
