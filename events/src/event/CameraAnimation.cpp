// What an actor does for the flows: camera animations.
#include "event/EventActor.h"
#include "event/FlowRunner.h"
#include "game/Camera.h"
#include "game/LoadManager.h"
#include "game/World.h"

// Parts of the SDK's animation classes (nn::g3d).
struct AnimFrameCtrl {
    void setFrame(float frame) noexcept { mFrame = mPolicy(frame, mStart, mEnd, mUserData); }
    void update();  // 0x0fdd5d0

    float mFrame;                                   // 0x00
    float mStart;                                   // 0x04
    float mEnd;                                     // 0x08
    float mStep;                                    // 0x0c
    float (*mPolicy)(float, float, float, void*);  // 0x10
    void* mUserData;                                // 0x18
};
struct CameraAnimResult;
struct ResCameraAnim {
    char _00[4];
    uint16_t _0 : 8, mRotationMode : 1, _1 : 1, mProjectionMode : 1, _2 : 5;  // 0x04
};
class CameraAnimObj {
public:
    virtual void _0();
    virtual void _1();
    virtual void _2();
    virtual void calculate() noexcept;

    AnimFrameCtrl* mFrameCtrl;  // 0x08
    char _10[0x38];
    CameraAnimResult* mResult;  // 0x48
    char _50[0x10];
    ResCameraAnim* mResource;   // 0x60
};

namespace event {

struct CameraClip {
    char _00[8];
    CameraAnimObj* mAnim;  // 0x08
};

struct BlendView {
    void finish();              // 0x00c1a80
    void start(float seconds);  // 0x00c2120
    bool isDone() const { return mTarget == nullptr || mIsDone; }
    char _000[0x20];
    void* mTarget;         // 0x020
    char _028[0x18];
    CameraParams mParams;  // 0x040
    char _240[0xc];
    bool mIsDone;          // 0x24c
};

// 0x0112e40 _ZN5event14showCameraClipERKNSt3__110shared_ptrINS_10CameraClipEEERK5PlaceNS_14CameraControlsE
void showCameraClip(const std::shared_ptr<CameraClip>& clip, const Place& origin, CameraControls controls) {
    clip->mAnim->calculate();
    CameraParams params;
    params.set(clip->mAnim->mResult, origin, clip->mAnim->mResource->mProjectionMode, clip->mAnim->mResource->mRotationMode, controls);
    std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
    BlendView& blend = *reinterpret_cast<BlendView*>(reinterpret_cast<char*>(camera.get()) + 0x2d0);
    blend.mParams = params;
    if (blend.isDone()) blend.finish();
    else blend.start(0.0f);
}

// 0x0111eb0 _ZN5event10EventActor19playCameraAnimationERKNS_9ActionArgERK5PlaceRKN3ore10StringViewENS_14CameraControlsEf
// 0x0112c30 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_2NS_9allocatorISF_EEFvfEED2Ev
// 0x0112c50 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_2NS_9allocatorISF_EEFvfEED0Ev
// 0x0112c90 _ZNKSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_2NS_9allocatorISF_EEFvfEE7__cloneEv
// 0x0112d20 _ZNKSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_2NS_9allocatorISF_EEFvfEE7__cloneEPNS0_6__baseISI_EE
// 0x0112d90 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_2NS_9allocatorISF_EEFvfEE7destroyEv
// 0x0112da0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_2NS_9allocatorISF_EEFvfEE18destroy_deallocateEv
// 0x0112dd0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_2NS_9allocatorISF_EEFvfEEclEOf
// 0x0112de0 _ZZN5event10EventActor19playCameraAnimationERKNS_9ActionArgERK5PlaceRKN3ore10StringViewENS_14CameraControlsEfENK3$_2clEf
// 0x01130c0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_1NS_9allocatorISF_EEFvvEED2Ev
// 0x01130e0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_1NS_9allocatorISF_EEFvvEED0Ev
// 0x0113120 _ZNKSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_1NS_9allocatorISF_EEFvvEE7__cloneEv
// 0x0113180 _ZNKSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_1NS_9allocatorISF_EEFvvEE7__cloneEPNS0_6__baseISI_EE
// 0x01131c0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_1NS_9allocatorISF_EEFvvEE7destroyEv
// 0x01131d0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_1NS_9allocatorISF_EEFvvEE18destroy_deallocateEv
// 0x0113200 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_1NS_9allocatorISF_EEFvvEEclEv
// 0x0113210 _ZZN5event10EventActor19playCameraAnimationERKNS_9ActionArgERK5PlaceRKN3ore10StringViewENS_14CameraControlsEfENK3$_1clEv
// 0x0113250 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_0NS_9allocatorISF_EEFbvEED2Ev
// 0x0113270 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_0NS_9allocatorISF_EEFbvEED0Ev
// 0x01132b0 _ZNKSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_0NS_9allocatorISF_EEFbvEE7__cloneEv
// 0x0113340 _ZNKSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_0NS_9allocatorISF_EEFbvEE7__cloneEPNS0_6__baseISI_EE
// 0x01133b0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_0NS_9allocatorISF_EEFbvEE7destroyEv
// 0x01133c0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_0NS_9allocatorISF_EEFbvEE18destroy_deallocateEv
// 0x01133f0 _ZNSt3__110__function6__funcIZN5event10EventActor19playCameraAnimationERKNS2_9ActionArgERK5PlaceRKN3ore10StringViewENS2_14CameraControlsEfE3$_0NS_9allocatorISF_EEFbvEEclEv
// 0x0113400 _ZZN5event10EventActor19playCameraAnimationERKNS_9ActionArgERK5PlaceRKN3ore10StringViewENS_14CameraControlsEfENK3$_0clEv
// 0x01126b0 _ZNKSt3__18functionIFNS_10shared_ptrIN5event10CameraClipEEERKN3ore10StringViewEEEclES8_
// 0x0112bd0 _ZNSt3__110shared_ptrIN5event10CameraClipEED2Ev
ActionResult EventActor::playCameraAnimation(const ActionArg& arg, const Place& origin, const ore::StringView& name,
                                             CameraControls controls, float chaseRatio) {
    if (!mFindCameraClip) return {};
    int trigger = arg.trigger();
    std::shared_ptr<CameraClip> clip = mFindCameraClip(name);
    if (!clip) return {};
    if (trigger == ActionContext::cTrigger_Normal || trigger == ActionContext::cTrigger_Enter) {
        clip->mAnim->mFrameCtrl->setFrame(0.0f);
        clip->mAnim->calculate();
    CameraParams params;
    params.set(clip->mAnim->mResult, origin, clip->mAnim->mResource->mProjectionMode, clip->mAnim->mResource->mRotationMode, controls);
        std::shared_ptr<CameraObject> camera = LoadManager::instance().mCameras.mMain;
        camera->enable();
        camera->blend(chaseRatio, params);
    }
    if (trigger == ActionContext::cTrigger_Normal) {
        return World::instance().mTasks.wait(
            [clip, origin, controls] {
                clip->mAnim->mFrameCtrl->update();
                showCameraClip(clip, origin, controls);
                return clip->mAnim->mFrameCtrl->mFrame >= clip->mAnim->mFrameCtrl->mEnd;
            },
            [clip] { clip->mAnim->mFrameCtrl->setFrame(clip->mAnim->mFrameCtrl->mEnd); }, 0, TaskOptions());
    }
    clip->mAnim->mFrameCtrl->mStep = 0;
    runClip(arg.runner(), arg, nullptr, [clip, origin, controls](float frame) {
        clip->mAnim->mFrameCtrl->setFrame(frame);
        showCameraClip(clip, origin, controls);
    }, nullptr);
    return {};
}

// 0x0111b80 _ZN5event10EventActor30playActorOriginCameraAnimationERKNS_9ActionArgERKNSt3__110shared_ptrINS_10LevelActorEEE
ActionResult EventActor::playActorOriginCameraAnimation(const ActionArg& arg, const std::shared_ptr<LevelActor>& actor) {
    ore::StringView name = arg.params().getString("name");
    float chaseRatio = arg.params().getFloat("chaseRatio");
    float x = arg.params().getFloat("offsetX");
    float y = arg.params().getFloat("offsetY");
    float z = arg.params().getFloat("offsetZ");
    bool ignoreRotation = arg.params().getBool("ignoreRotation");
    CameraControls controls;
    controls.set(CameraControls::LOOK_AT_DISTANCE, arg.params().getBool("lookAtDistanceCtrl"));
    controls.set(CameraControls::NEAR_CLIP, arg.params().getBool("nearClipDistanceCtrl"));
    controls.set(CameraControls::FAR_CLIP, arg.params().getBool("farClipDistanceCtrl"));
    controls.set(CameraControls::ASPECT_RATIO, arg.params().getBool("aspectRatioCtrl"));
    Place origin = ignoreRotation ? Place{actor->worldPosition(), nn::util::Quaternion::ConstantIdentity, nn::util::Vector3f::ConstantOne} : actor->world();
    origin.mPosition = nn::util::Vector3f(x, y, z) + origin.mPosition;
    return playCameraAnimation(arg, origin, name, controls, chaseRatio);
}

struct LevelArea {
    struct Shape { char _00[0x20]; nn::util::Vector3f mMin, mMax; };
    char _000[0x1a8];
    Shape* mShape;  // 0x1a8
};
struct LevelView { char _000[0x228]; LevelArea* mArea; };

// 0x0113930 _ZN5event10EventActor19playCameraAnimationERKNS_9ActionArgEh
ActionResult EventActor::playCameraAnimation(const ActionArg& arg, uint8_t kind) {
    ore::StringView name = arg.params().getString("name");
    float chaseRatio = arg.params().getFloat("chaseRatio");
    float x = arg.params().getFloat("offsetX");
    float y = arg.params().getFloat("offsetY");
    float z = arg.params().getFloat("offsetZ");
    nn::util::Vector3f offset(x, y, z);
    Place origin{nn::util::Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, nn::util::Vector3f::ConstantOne};
    CameraControls controls;
    controls.set(CameraControls::LOOK_AT_DISTANCE, arg.params().getBool("lookAtDistanceCtrl"));
    controls.set(CameraControls::NEAR_CLIP, arg.params().getBool("nearClipDistanceCtrl"));
    controls.set(CameraControls::FAR_CLIP, arg.params().getBool("farClipDistanceCtrl"));
    controls.set(CameraControls::ASPECT_RATIO, arg.params().getBool("aspectRatioCtrl"));
    switch (kind) {
    case 1: {
        std::shared_ptr<Level> level = World::instance().mScene->findLevel();
        if (level) {
            LevelArea* area = reinterpret_cast<LevelView*>(level.get())->mArea;
            if (area) {
                const nn::util::Vector3f &from = area->mShape->mMin, &to = area->mShape->mMax;
                nn::util::Vector3f center(0.0f, 0.0f, 0.0f);
                center.SetX((from.GetX() + to.GetX()) * 0.5f);
                center.mValue[2] = (from.GetZ() + to.GetZ()) * 0.5f;
                origin = Place{center, nn::util::Quaternion::ConstantIdentity, nn::util::Vector3f::ConstantOne};
            }
        }
        break;
    }
    case 2:
        bool ignoreRotation = arg.params().getBool("ignoreRotation");
        origin = ignoreRotation ? Place{mActor.lock()->worldPosition(), nn::util::Quaternion::ConstantIdentity, nn::util::Vector3f::ConstantOne} : mActor.lock()->world();
        break;
    }
    origin.mPosition = offset + origin.mPosition;
    return playCameraAnimation(arg, origin, name, controls, chaseRatio);
}

}  // namespace event
