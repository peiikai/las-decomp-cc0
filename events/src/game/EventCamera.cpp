// The camera that events move. Names are guesses.
#include "game/EventCamera.h"

std::shared_ptr<CameraShake> createShake(Actor* owner, const ore::StringView& name, const std::shared_ptr<SceneObject>& parent);   // 0x00c6320
std::shared_ptr<SceneCamera> createCamera(Actor* owner, const ore::StringView& name, const std::shared_ptr<SceneObject>& parent);  // 0x00c6b00

// NON_MATCHING 0x07dc6a0 _ZN11EventCameraC1ERK13ActorArgumenti: 9 words
EventCamera::EventCamera(const ActorArgument& argument, int index) : Actor(argument), mIndex(index), mChaseRatio(0.058f) {}

// NON_MATCHING 0x07dc800 _ZN11EventCameraD1Ev: 30 words
// NON_MATCHING 0x07dc8f0 _ZN11EventCameraD0Ev: 32 words
EventCamera::~EventCamera() {}

// NON_MATCHING 0x07dc9f0 _ZN11EventCamera3_v4Ev: 158 words, the game knows that createCamera does not change the parent it is given
void EventCamera::_v4() {
    mShake = createShake(this, "shaker", nullptr);
    mCamera = createCamera(this, "locator", mShake);
    mBlend.setTarget([this]() -> CameraParams& { return mCamera->mParams; });
    disable();
}

// 0x07dcd30 _ZN11EventCamera3_v7Ev
void EventCamera::_v7() noexcept {
    mBlend.setTarget(nullptr);
    mCamera.reset();
    mShake.reset();
}

// 0x07dce30 _ZN11EventCamera3_v8Ev
void EventCamera::_v8() {
    LevelManager& manager = LevelManager::instance();
    std::shared_ptr<CurrentLevel> level = manager.level(mIndex);
    mBlend.setNow(level->camera());
    manager.setCamera(mIndex, mCamera, 1.0f, 2);
    mChaseRatio = 0.058f;
}

// NON_MATCHING 0x07dcfd0 _ZN11EventCamera3_v9Ev: 67 words
void EventCamera::_v9() {
    LevelManager& manager = LevelManager::instance();
    mShake->stop();
    if (manager.camera(mIndex, 2) == mCamera) manager.removeCamera(mIndex, mChaseRatio, 2);
}
