#pragma once
#include <stdint.h>
#include "util/Singleton.h"

// Placeholder name: the manager object the queries below read.
class GameSession : public Singleton<GameSession> {
public:
    GameSession();   // 0x0dee290
    ~GameSession();  // 0x0dee060

    void start();    // 0x0df2340
    void cancel();   // 0x0df2780
    void end();      // 0x0df2360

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
