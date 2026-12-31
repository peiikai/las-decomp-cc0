// Knows the player. Names are guesses; the same class as in families/lib/linked.cpp and lib/play_animation.cpp.
#pragma once
#include <memory>
#include "lib/actor.h"

struct PlayerActor : Actor {};                   // guess: a class of its own, its pointer has other counts than that of Actor (0x015d730)
struct Pads;                                     // guess: the controllers, see families/late/ui_pad.cpp
struct PlayerManager {
    PlayerManager();                             // 0x0007370
    static void destroy(PlayerManager* p);       // 0x001bcf0
    static PlayerManager& instance() {
        if (!sInstance) {
            sInstance.reset(new PlayerManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    std::shared_ptr<PlayerActor> player() const { return mPlayer; }
    char _0[0x4a8]; void* mScene; char _4b0[8];
    std::shared_ptr<PlayerActor> mPlayer;        // 0x4b8
    char _4c8[0x50];
    std::shared_ptr<Pads> mPads;          // 0x518
    char _528[0x198];
    static std::unique_ptr<PlayerManager, void (*)(PlayerManager*)> sInstance;       // 0x1c97188
};
