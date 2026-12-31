#pragma once
// A behavior that watches a node of the scene and works through a list of steps (vtables 0x1c49850 and 0x1c499f0). Names are guesses; offsets from the game.
#include "lib/behavior.h"
#include <vector>

struct WatchedNode; struct WatchedShape;
void giveBack(void* step);                                    // 0xfee220
struct Step { virtual ~Step(); };
struct StepEnd { void operator()(Step* step) const { step->~Step(); giveBack(step); } };

struct HandleState {
    std::shared_ptr<WatchedShape> mShape;                           // 0x8 in the handle
    long m18 = 0;
    bool m20 = false, m21 = false, m22 = false;
    int m24 = 0, m28 = 0;
};
struct Handle {                                              // vtable 0x1c35300
    virtual ~Handle() {}
    HandleState mState;
    bool m30 = false;
    int m34 = 0x400;
};

struct Watch : Behavior {
    Watch(const Place& place, std::shared_ptr<WatchedNode> node) : Behavior(place), mNode(node) {}
    ~Watch() override {}
    void onActiveChanged() override;
    Handle mHandle;                                          // 0x58
    std::weak_ptr<WatchedNode> mNode;                               // 0x90
};

struct StepWatch : Watch {
    template <class K> StepWatch(const Place& place, std::shared_ptr<WatchedNode> node, K kind) : Watch(place, node), mKind((int)kind) {}
    StepWatch(const Place& place, std::shared_ptr<WatchedNode> node) : Watch(place, node), mKind(2) {}
    ~StepWatch() override;                                   // 0x10545d0, 0x10547b0
    void onActiveChanged() override;
    std::vector<std::unique_ptr<Step, StepEnd>> mSteps;               // 0xa0
    int mKind;                                               // 0xb8
};

// The same class as Watch, as code sees it that does not know the constructor (it is in lib/watch_base.cpp).
struct NodeWatch : Behavior {
    NodeWatch(const Place& place, std::shared_ptr<WatchedNode> node);
    ~NodeWatch() override;
    Handle mHandle;                                          // 0x58
    std::weak_ptr<WatchedNode> mNode;                        // 0x90
};
