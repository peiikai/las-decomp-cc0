#pragma once
#include "game/Camera.h"
#include "game/ToneMap.h"
#include "game/Transform.h"

// The camera that events move. It is the same object as CameraObject in Camera.h, here with all its members. Names are guesses.
class EventCamera : public Actor {
public:
    EventCamera(const ActorArgument& argument, int index);  // 0x07dc6a0
    ~EventCamera() override;                                // 0x07dc800
    void _v4() override;                                    // 0x07dc9f0, onStart of SceneObject
    void _v7() noexcept override;                           // 0x07dcd30, onFinish
    void _v8() override;                                    // 0x07dce30, onActivate
    void _v9() override;                                    // 0x07dcfd0, onDeactivate

    int mIndex;                            // 0x2a4, which of the cameras of LevelManager it takes the place of
    std::shared_ptr<CameraShake> mShake;   // 0x2a8
    std::shared_ptr<SceneCamera> mCamera;  // 0x2b8
    CameraBlend mBlend;                    // 0x2d0
    float mChaseRatio;                     // 0x520
};
static_assert(__builtin_offsetof(EventCamera, mBlend) == 0x2d0 && sizeof(EventCamera) == 0x530, "layout");
