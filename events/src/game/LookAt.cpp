// The camera that looks at a place. All names are guesses.
#include "game/Camera.h"
#include "game/World.h"

// What Level::mZones really is; only its kind is needed here.
struct ZoneRules {
    virtual void _00(); virtual void _08(); virtual void _10(); virtual void _18(); virtual void _20();
    virtual void _28(); virtual void _30(); virtual void _38(); virtual void _40();
    virtual uint8_t kind();
};
enum { cZones_Inside = 3 };

// How far away and from where the camera looks.
struct LookAtView {
    float mDistance;    // 0x00
    float mHeight;      // 0x04
    float mPitch;       // 0x08
    float mFieldOfView; // 0x0c
    bool mKeepsTurn;    // 0x10
    bool _11, _12, _13;
};
// The cameras of the place the player is in, if they are in use.
// 0x07df780 _Z13activeCamerasv
std::shared_ptr<ZoneCameras> activeCameras() {
    std::shared_ptr<Zone> zone = World::instance().mZone;
    if (!isAlive(zone)) return nullptr;
    const std::shared_ptr<ZoneCameras> cameras = zone->cameras();
    if (!isAlive(cameras)) return nullptr;
    if (!(cameras->mFlags & ZoneCameras::ACTIVE)) return nullptr;
    return cameras;
}

static const LookAtView cLookAt = {16.0f, -0.95f, -35.0f, 26.231287f, false, true, false, false};
static const LookAtView cLookAtInside = {16.0f, -1.0f, -35.0f, 26.231287f, false, true, false, false};

std::shared_ptr<CameraBlendTask> lookAtWith(CameraObject& camera, const nn::util::Vector3f& position, const LookAtView& view, float chaseRatio, float distanceOffset);  // 0x07ddcc0

// 0x07ddb00 _ZN12CameraObject6lookAtERKN2nn4util8Vector3fEff
std::shared_ptr<CameraBlendTask> CameraObject::lookAt(const nn::util::Vector3f& position, float chaseRatio, float distanceOffset) {
    std::shared_ptr<Level> level = World::instance().mScene->findLevel();
    if (level) {
        if (ZoneRules* rules = reinterpret_cast<ZoneRules*>(level->mZones)) {
            if (rules->kind() == cZones_Inside) return lookAtWith(*this, position, cLookAtInside, chaseRatio, distanceOffset);
        }
    }
    return lookAtWith(*this, position, cLookAt, chaseRatio, distanceOffset);
}
