// Queries about the current time-attack / chamber game.
#include "util/Singleton.h"
#include "event/EventArgs.h"

// Placeholder name: the manager object the queries below read.
class GameSession : public Singleton<GameSession> {
public:
    GameSession();   // 0x0dee290
    ~GameSession();  // 0x0dee060

    void start();    // 0x0df2340
    void cancel();   // 0x0df2780

    uint8_t mMode;         // 0x00
    char _01[7];
    uint8_t mResult;       // 0x08
    uint8_t mIsNewRecord;  // 0x09
    char _0a[6];
    void* mTimeAttack;     // 0x10
    uint8_t mState;        // 0x18
    char _19[0x1b7];

    static std::unique_ptr<GameSession> sInstance;  // 0x1cbb110
};
static_assert(sizeof(GameSession) == 0x1d0, "size");

int getTimeAttackResult(void* timeAttack);  // 0x0dee190

namespace event {

// 0x0812770 _ZN5event11GetGameModeERKNS_8QueryArgE
int GetGameMode(const QueryArg&) { return GameSession::instance().mMode == 2 ? 2 : 1; }

// 0x0812870 _ZN5event9IsPlayingERKNS_8QueryArgE
int IsPlaying(const QueryArg&) {
    uint8_t state = GameSession::instance().mState;
    return state != 0 && state != 4;
}

// 0x0812970 _ZN5event11IsNewRecrodERKNS_8QueryArgE
int IsNewRecrod(const QueryArg&) { return GameSession::instance().mIsNewRecord; }

// 0x0812a60 _ZN5event19GetTimeAttackResultERKNS_8QueryArgE
int GetTimeAttackResult(const QueryArg&) { return getTimeAttackResult(GameSession::instance().mTimeAttack); }

// 0x0812b50 _ZN5event13GetGameResultERKNS_8QueryArgE
int GetGameResult(const QueryArg&) { return GameSession::instance().mResult; }

struct StartGame { ActionResult operator()(const ActionArg&) const; };
struct CancelGame { ActionResult operator()(const ActionArg&) const; };

// 0x08131a0 _ZNK5event9StartGameclERKNS_9ActionArgE
ActionResult StartGame::operator()(const ActionArg&) const {
    GameSession::instance().start();
    return {};
}

// 0x08130a0 _ZNK5event10CancelGameclERKNS_9ActionArgE
ActionResult CancelGame::operator()(const ActionArg&) const {
    GameSession::instance().cancel();
    return {};
}

// 0x080b630 _ZN5event13SetGameConfigEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void SetGameConfig(ActionResult* out, const ActionArg& arg) {
    int mode = arg.params().getInt("mode");
    GameSession::instance().mMode = mode;
    finishImmediately(out);
}

}  // namespace event
