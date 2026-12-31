#pragma once
#include <stdint.h>
#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>
#include "game/CameraParams.h"
#include "game/Tasks.h"
#include "game/Transform.h"
#include "nn/Vector3f.h"
#include "util/StringView.h"

// Placeholder names: the running game world. Offsets are exact.
extern float gFramesPerSecond;  // 0x1cc6e7c
extern float gSecondsPerFrame;  // 0x1cc6e88

struct ZoneObject;

// The values of the depth of field. An event can put the three that make things unsharp aside. Names are guesses.
struct DepthOfFieldValues {
    DepthOfFieldValues(const DepthOfFieldValues& other) noexcept;  // 0x07d6850
    void hide() {
        mHidden[0] = _170;
        _170 = 0;
        mHidden[1] = _18c[0];
        mHidden[2] = _18c[1];
        _18c[0] = _18c[1] = 0;
        mIsHidden = true;
    }
    void show() {
        if (!mIsHidden) return;
        _170 = mHidden[0];
        _18c[0] = mHidden[1];
        _18c[1] = mHidden[2];
        mIsHidden = false;
    }

    char _000[0x170];
    float _170;
    char _174[0x18];
    float _18c[2];
    char _194[0x30];
    float mHidden[3];    // 0x1c4
    bool mIsHidden : 1;  // 0x1d0
    char _1d1[0xf];
};

// Post-effect values put aside while an event uses its own.
class StashedValues {
public:
    void popIntensity(float seconds) {
        if (mIntensities.empty()) return;
        unsigned frames = unsigned(seconds * gFramesPerSecond);
        bool isNow = uint8_t(frames) == 0;
        mFrame = 0;
        mFrames = frames;
        mFramesLeft = frames;
        mDirection = 1;
        if (isNow) updateIntensity();
    }
    void updateIntensity();      // 0x07dbd70, one frame
    void save(unsigned frames);  // 0x07db450
    void pop(unsigned frames);   // 0x07db520
    void change(const char* name, size_t length, int frames);  // 0x07d9fc0, really takes the name by reference
    void change(const ore::StringView& name, int frames) { change(name.data(), name.size(), frames); }
    void set(ZoneObject* zone, bool now);  // 0x07d80b0
    void saveIntensity(float attenuation, unsigned frames);  // 0x07db5f0

    void start(int frames) {
        mDepthFrames = frames;
        mDepthStep = frames == 0 ? 0.0f : 1.0f / frames;
        mDepthRatio = 0;
        mIsDepthChanging = true;
    }

    char _00[0x18];
    DepthOfFieldValues* mDepth;                      // 0x18
    std::unique_ptr<DepthOfFieldValues> mDepthGoal;  // 0x20
    char _28[0x58];
    float mDepthStep;     // 0x80, for one frame
    float mDepthRatio;    // 0x84
    int mDepthFrames;     // 0x88
    std::unordered_map<unsigned, float> mIntensities;  // 0x90, of every light by its number
    float mIntensityGoal; // 0xb8
    uint8_t mFrames;      // 0xbc
    uint8_t mFrame;       // 0xbd
    uint8_t mFramesLeft;  // 0xbe
    int8_t mDirection;    // 0xbf, 1 or -1
    bool mIsDepthChanging;  // 0xc0
};

// Saves the game without being asked.
struct AutoSave {
    void request(int reason, bool isForced);  // 0x0e0b430
    void requestCaptureFirst(int reason);     // 0x0e0b520, takes the picture for the save at once
};

// How a level goes over from one camera to the next.
struct CameraBlend {
    CameraBlend() : mUsed(0), mTime(0), mDuration(0), mCurve(0), mIsDone(true) {}
    bool isDone() const { return !mTarget || mIsDone; }
    void setTarget(std::function<CameraParams&()> target);        // 0x00c1f30, the values that are changed
    void setNow(const CameraParams& params);                       // 0x00c3af0
    void finish();  // 0x00c1a80, at once

    std::function<CameraParams&()> mTarget;  // 0x000
    unsigned mUsed;                          // 0x030, which values
    CameraParams mGoal;                      // 0x040
    float mTime;                             // 0x240, the names of these three are guesses
    float mDuration;                         // 0x244
    int mCurve;                              // 0x248
    bool mIsDone;                            // 0x24c
};

// The level that is drawn (found by its post-effect values first).
struct PostEffects {
    void changeDepthOfField(const ore::StringView& name, int frames) { mDepthOfField.change(name, frames); }

    const nn::util::Vector3f& position() const noexcept {
        if (mTransform) return mTransform->worldPosition();
        return gDefaultPlace.mPosition;
    }

    // Really a member of the main camera, see CurrentLevel: two classes are mixed here.
    const CameraParams& camera() const { return reinterpret_cast<const CameraParams&>(mDepthOfField); }
    const nn::util::Vector3f& lookAt() {
        if (mCameraFlags & cCamera_LookAtChanged) {
            mLookAt = camera().lookAt();
            mCameraFlags &= ~cCamera_LookAtChanged;
        }
        return mLookAt;
    }
    enum : unsigned { cCamera_LookAtChanged = 4 };

    char _000[0x40];
    unsigned mFlags;              // 0x040
    char _044[0x3c];
    Transform* mTransform;        // 0x080
    char _088[8];
    AutoSave mAutoSave;           // 0x090
    char _091[0x22f];
    CameraBlend mCameraBlend;     // 0x2c0
    StashedValues mDepthOfField;  // 0x510
    char _5d8[0x28];
    nn::util::Vector3f mLookAt;   // 0x600, main camera
    char _610[8];
    std::shared_ptr<struct PlaceState> mPlaceState;  // 0x618, what is special about the place, a guess
    char _628[0xd8];
    unsigned mCameraFlags;        // 0x700, main camera
    char _704[0xc];
    std::shared_ptr<class LevelLighting> mLighting;  // 0x710
};

// Things in a level can be gone before the last reference to them is.
template <class T>
bool isAlive(std::shared_ptr<T> object) {
    return object && !(object->mFlags & 0x40000000);
}

// A type of the game's own run-time type information.
class TypeId {
public:
    TypeId() {}
    virtual void _0() const;
};
class DynamicObject {
public:
    virtual bool isKindOf(const TypeId& type) const = 0;
};
template <class T, class U>
T* dynamicCast(U* object) {
    const TypeId& type = T::typeId();
    return object != nullptr && object->isKindOf(type) ? static_cast<T*>(object) : nullptr;
}

class ZoneOverwriter : public DynamicObject {
public:
    static const TypeId& typeId();                         // 0x08008b0
    void overwrite(const ore::StringView& conditionName);  // 0x08f1750
};

// One zone of a level.
struct ZoneArea {
    bool contains(const nn::util::Vector3f& p) const {
        return p.GetX() <= mMax.GetX() && p.GetX() >= mMin.GetX() && p.GetY() <= mMax.GetY() && p.GetY() >= mMin.GetY() &&
               p.GetZ() <= mMax.GetZ() && p.GetZ() >= mMin.GetZ();
    }

    char _00[0x20];
    nn::util::Vector3f mMin;  // 0x20
    nn::util::Vector3f mMax;  // 0x30
    char _40[0x24];
    unsigned mIndex;          // 0x64
};
struct ZoneObject {
    ZoneObject* settings() const;

    char _000[0xb5];
    uint8_t mEnvironment;     // 0x0b5, a guess
    char _0b6[0x3a];
    char mDepthOfField[0x20];  // 0x0f0, name of the values
    size_t mDepthOfFieldLength;  // 0x110
    char _118[0x88];
    struct Level* mLevel;     // 0x1a0
    ZoneArea* mArea;          // 0x1a8
};
// Shows or hides what belongs to a zone; really takes the vector.
void setZoneVisible(std::vector<ZoneObject*>::iterator it, std::vector<ZoneObject*>::iterator end, int zone, bool visible);  // 0x0866d90

struct Level {
    struct ZoneMemory { void keep(int zone); };                  // 0x0866bc0, a guess
    std::shared_ptr<Waitable> loadZone(int zone);                // 0x08661e0, nothing if it is there already

    char _000[0x208];
    DynamicObject* mZones;            // 0x208
    std::vector<ZoneObject*> mZoneObjects;  // 0x210
    char _228[0x100];
    std::shared_ptr<class CameraObject> mFocusCamera;  // 0x328
    char _338[0x98];
    ZoneMemory mZoneMemory;           // 0x3d0
};

// What the zone is set to: the entry of its number in the level.
inline ZoneObject* ZoneObject::settings() const { return mLevel->mZoneObjects.at(mArea->mIndex); }

struct Scene {
    std::shared_ptr<PostEffects> findPostEffects() const;  // 0x0011b70
    std::shared_ptr<Level> findLevel() const;              // 0x001b730
};

// The place the player is in.
struct CameraPresets {
    void setOffset(nn::util::Vector3f offset) noexcept;  // 0x00c8c40, throws nothing (seen in its callers)
    void apply(const char* name, size_t length, float chaseRatio);  // 0x00c8ca0, really takes the name by reference
    static int find(const char* name, size_t length);               // 0x00c8d30, -1 if there is none

    char _000[8];
    float mPitch;         // 0x008
    char _00c[0x94];
    float mDistanceX;     // 0x0a0
    float mDistanceY;     // 0x0a4
    float mAngle;         // 0x0a8
    float mRoll;          // 0x0ac
    char _0b0[0x48];
    float mNear;          // 0x0f8
    float mFar;           // 0x0fc
    char _100[0x40];
    float mChaseRatio;    // 0x140
    char _144[0x10];
    int8_t mPreset;       // 0x154
    int8_t mLastPreset;   // 0x155
    char _156;
    bool mIsScrolled;     // 0x157, Zelda walks with the player no longer: a guess
};
struct ZoneCameras {
    enum : unsigned { ACTIVE = 8 };  // a guess
    char _000[0x40];
    unsigned mFlags;         // 0x040
    char _044[0x36c];
    CameraPresets mPresets;  // 0x3b0
};
// Who walks along with the player. All names are guesses.
struct CompanionState {
    std::shared_ptr<Actor> actor() const { return mActor; }
    char _000[0x128];
    std::shared_ptr<Actor> mActor;  // 0x128
};
class Companion {
public:
    virtual ~Companion();
    virtual void _v2();
    virtual void _v3();
    virtual uint8_t kind();                           // 1 to 4, else nobody
    virtual std::shared_ptr<CompanionState> state();
};
struct Zone {
    std::shared_ptr<Companion> companion() const { return mCompanion; }
    std::shared_ptr<ZoneCameras> cameras() const { return mCameras; }
    std::shared_ptr<Actor> player() const { return mPlayer; }
    enum : unsigned { NO_SPECIAL_MUSIC = 0x10000 };
    char _0000[0x40];
    unsigned mFlags;  // 0x0040
    char _0044[0x2b4];
    std::shared_ptr<Actor> mPlayer;  // 0x02f8
    char _0308[0x10];
    std::shared_ptr<ZoneCameras> mCameras;  // 0x0318
    char _0328[0x1864];
    unsigned mMusicFlags;  // 0x1b8c
    char _1b90[8];
    std::shared_ptr<Companion> mCompanion;  // 0x1b98
};

// Decides whether the game may open an applet of the console. The name is a guess.
struct AppletControl {
    enum { cAllowed = 1 };
    char _000[0x548];
    unsigned mFlags;  // 0x548
};

class World {
public:
    World();  // 0x0007370
    static void destroy(World* world);  // 0x001bcf0
    static World& instance() {
        if (!sInstance) sInstance = std::unique_ptr<World, void (*)(World*)>(new World, &destroy);
        return *sInstance;
    }

    char _000[0x60];
    TaskManager mTasks;  // 0x060
    char _1b0[0x2f8];
    Scene* mScene;       // 0x4a8
    char _4b0[8];
    std::shared_ptr<Zone> mZone;  // 0x4b8
    char _4c8[0x1f];
    uint8_t mEnvironment;         // 0x4e7, of the zone that is looked at
    char _4e8[0x30];
    std::shared_ptr<AppletControl> mAppletControl;  // 0x518
    char _528[0x68];
    std::shared_ptr<class LightManager> mLights;    // 0x590, a guess
    char _5a0[0x40];
    class PlayStatistics* mStatistics;              // 0x5e0
    char _5e8[0xd8];

    static std::unique_ptr<World, void (*)(World*)> sInstance;  // 0x1c97188
};
static_assert(sizeof(World) == 0x6c0, "size");
