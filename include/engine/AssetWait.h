#pragma once
// Waits for many files at once: the signal comes when the last one is there. Names are ours.
#include "engine/AssetLoader.h"
#include "engine/Signal.h"

namespace engine {

struct AssetWaitEnd : Signal<void()> {
    AssetWaitEnd() : Signal(cMode_Once) {}
};
struct AssetWaitBase {
    virtual ~AssetWaitBase() {}
    AssetWaitEnd mEnded;                // +0x08
};
class AssetWait : public AssetWaitBase {        // size 0x68
public:
    AssetWait() : mCount(0) {}
    std::atomic<int> mCount;            // +0x60
};

__attribute__((noinline)) inline std::shared_ptr<AssetWait> makeWait() { return std::make_shared<AssetWait>(); }       // 0x10ae100

}  // namespace engine
