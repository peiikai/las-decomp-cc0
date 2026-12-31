#pragma once
#include <deque>
#include <memory>
#include "engine/Signal.h"
#include "game/Tasks.h"

namespace event {
class FlowPlayer;

// An event that runs. The player can skip it.
class RunningEvent : public ActionTask {
public:
    engine::SignalBase<void()>::State& ended() override { return mDone.mState; }
    bool isDone() override { return !mDone.isUsed(); }
    void skip() override;  // 0x081f2b0
    bool isSkipped() override { return mIsSkipped; }

    EndSignal mDone;                      // 0x08
    std::shared_ptr<FlowPlayer> mPlayer;  // 0x60
    char _70[0x10];
    bool mIsSkipped;                      // 0x80
};
}  // namespace event

// Makes the files of events out of what is on the card.
class AssetLoader {
public:
    virtual void _0();
};
class EventFileCalls {
public:
    virtual void _0();
};


// Placeholder name: loads things in the background, one after another.
class LoadManager {
public:
    LoadManager();   // 0x081c100
    ~LoadManager();  // 0x081c470
    void removeCameras();  // 0x081c6c0
    void openCommonFile(); // 0x081cae0
    void skipCurrent();    // 0x081f270
    static void destroy(LoadManager* manager);  // 0x081c430
    static LoadManager& instance() {
        if (!sInstance) sInstance = std::unique_ptr<LoadManager, void (*)(LoadManager*)>(new LoadManager, &destroy);
        return *sInstance;
    }
    bool isIdle() const { return mTasks.empty(); }
    std::shared_ptr<event::RunningEvent> current() const {
        if (mTasks.empty()) return nullptr;
        return mTasks.front();
    }

    void* _0;                                               // never set
    EventFileCalls mCalls;                                  // 0x008
    AssetLoader mLoader;                                    // 0x010
    std::shared_ptr<class FileManager> mFiles;              // 0x018
    engine::Signal<void()> _28, _80, _d8, _130;               // what they tell is not known
    struct Cameras {
        std::shared_ptr<class CameraObject> mMain;
        std::shared_ptr<class CameraObject> mSecond;
    };
    Cameras mCameras;                                       // 0x188
    std::deque<std::shared_ptr<event::RunningEvent>> mTasks;  // 0x1a8
    bool mIsSkipping;                                       // 0x1d8

    static std::unique_ptr<LoadManager, void (*)(LoadManager*)> sInstance;  // 0x1cb24d8
};
static_assert(sizeof(LoadManager) == 0x1e0, "size");
LoadManager& loadManager();  // 0x081c070, for code outside the events; the name is a guess
