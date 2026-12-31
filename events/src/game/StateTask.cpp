// The base of the tasks that make up a state of the game. Names are guesses.
#include "game/Tasks.h"

class GameContext;  // what all states share, unknown

class StateTask : public std::enable_shared_from_this<StateTask>, public event::UpdateTask {
public:
    explicit StateTask(const std::shared_ptr<GameContext>& context);  // 0x082ae90

    std::shared_ptr<GameContext> mContext;  // 0x18
    EndSignal mDone;                        // 0x28
    bool _80;
};

// 0x082ae90 _ZN9StateTaskC2ERKNSt3__110shared_ptrI11GameContextEE
StateTask::StateTask(const std::shared_ptr<GameContext>& context) : mContext(context), _80(false) {}
