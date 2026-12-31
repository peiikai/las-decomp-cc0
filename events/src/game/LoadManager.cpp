// The object that knows the running event and what waits to be done. Names are guesses.
#include "game/LoadManager.h"
#include "event/FlowPlayer.h"
#include "game/AssetManager.h"
#include "game/Camera.h"
#include "game/World.h"

void openEventFiles(EventFileCalls* calls);  // 0x10883d0
void closeEventFiles();                      // 0x1088520

// 0x081c070 _Z11loadManagerv
LoadManager& loadManager() { return LoadManager::instance(); }

// 0x081f2b0 _ZN5event12RunningEvent4skipEv
void event::RunningEvent::skip() {
    if (RunningEvent::isDone()) return;
    if (mIsSkipped) return;
    mIsSkipped = true;
    if (mPlayer) mPlayer->skip();
}

void LoadManager::destroy(LoadManager* manager) { delete manager; }

// NON_MATCHING 0x081c100 _ZN11LoadManagerC2Ev: 111 words
LoadManager::LoadManager() : mIsSkipping(false) {
    openEventFiles(&mCalls);
    AssetManager& assets = AssetManager::instance();
    assets.add(&mLoader);
    openCommonFile();
}

// 0x081c470 _ZN11LoadManagerD2Ev
// 0x081c870 _ZNSt3__112__deque_baseINS_10shared_ptrIN5event12RunningEventEEENS_9allocatorIS4_EEED2Ev
// 0x081c960 _ZNSt3__112__deque_baseINS_10shared_ptrIN5event12RunningEventEEENS_9allocatorIS4_EEE5clearEv
// 0x081caa0 _ZNSt3__114__split_bufferIPNS_10shared_ptrIN5event12RunningEventEEENS_9allocatorIS5_EEED2Ev
LoadManager::~LoadManager() {
    removeCameras();
    mFiles.reset();
    AssetManager& assets = AssetManager::instance();
    assets.remove(cEventFiles);
    closeEventFiles();
}

// 0x081c6c0 _ZN11LoadManager13removeCamerasEv
void LoadManager::removeCameras() {
    if (isAlive(mCameras.mMain)) {
        mCameras.mMain->remove();
        mCameras.mMain.reset();
    }
    if (isAlive(mCameras.mSecond)) {
        mCameras.mSecond->remove();
        mCameras.mSecond.reset();
    }
}

// 0x081f270 _ZN11LoadManager11skipCurrentEv
void LoadManager::skipCurrent() {
    if (!mTasks.empty()) {
        mIsSkipping = true;
        mTasks.front()->RunningEvent::skip();
    }
}
