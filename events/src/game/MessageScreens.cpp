// Other screens that use the message screen. All names here are guesses.
#include "game/GameState.h"
#include "game/Hud.h"
#include "game/PanelDungeon.h"

struct MessageOwner : Screen {
    bool isBusy();       // 0x0f8c520
    void closeWithMessage();  // 0x0f22260
};

static inline void closeMessage(MessageOwner* owner) {
    LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
    if (screen) {
        screen.get()->cancel();
        ScreenManager::instance().close(owner->kind());
    }
}

// 0x0f22260 _ZN12MessageOwner16closeWithMessageEv
void MessageOwner::closeWithMessage() {
    if (isBusy()) return;
    closeMessage(this);
}

// The first dungeon that has not been received yet, or -1.
static int findNewDungeon() {
    const auto& infos = PanelDungeonManager::instance().mInfos;
    for (int i = 0; i < infos.size(); i++)
        if (!gGameData.mPanelSave->mReceived[infos[i].mIndex]) return i;
    return -1;
}

// 0x0f28250 _Z17showNewDungeonMsgv
void showNewDungeonMsg() {
    LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
    if (screen) {
        int index = findNewDungeon();
        screen.get()->setup(index, 0);
    }
}

struct MessageAmiibo { int mKind; };

// The part of an amiibo screen that asks whether to use the amiibo.
class AmiiboScreen {
public:
    struct State { void set(int state); };  // 0x0f20df0
    void onAnswer(int answer);              // 0x0f28500

    char _0000[0x1e0];
    State mState;                          // 0x01e0
    char _01e1[0x3d1f];
    std::weak_ptr<MessageAmiibo> mAmiibo;  // 0x3f00
};

// 0x0f28920 _ZNSt3__110__function6__funcIZN12AmiiboScreen8onAnswerEiE3$_0NS_9allocatorIS3_EEFvvEEclEv
// 0x0f28500 _ZN12AmiiboScreen8onAnswerEi
void AmiiboScreen::onAnswer(int answer) {
    if (answer != 0) {
        mState.set(2);
        return;
    }
    auto opening = ScreenManager::instance().open(MessageScreen::KIND);
    whenEnded(opening, [this] {
        LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
        if (screen) {
            int kind = mAmiibo.lock() ? mAmiibo.lock()->mKind : 0;
            screen.get()->ask(kind);
        }
    });
    mState.set(4);
}
