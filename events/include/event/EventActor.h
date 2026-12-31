#pragma once
#include <functional>
#include <memory>
#include <string>
#include "event/EventArgs.h"
#include "game/SceneObject.h"
#include "game/Transform.h"
#include "game/World.h"
#include "nn/Vector3f.h"

namespace event {

// The type between SceneObject and LevelActor.
struct ActorBase : SceneObject {
    TYPE_INFO(ActorBase, SceneObject);
};

// The type of LevelActor (0x1cab3e8), for code that comes from a SceneObject.
struct LevelObject : ActorBase {
    TYPE_INFO(LevelObject, ActorBase);
};

// An object of the level file. It knows other objects of the level by number.
struct LevelLink;
class LevelActor : public Actor {
public:
    static const TypeInfo* staticTypeInfo() {
        static const DerivedTypeInfo<ActorBase> info;  // 0x1cab3e0
        return &info;
    }
    LevelLink*& link(size_t index);  // 0x0022780

    // Each object keeps four switches in the save data.
    inline void setSwitch(int index, bool value);

    // Texts stand in the table of the level, or in the object itself when there is none.
    inline ore::StringView text(const Argument& argument) const;
    bool isText(const Argument& argument) const {
        return argument.mType == Argument::OWN_TEXT || (argument.mType == Argument::TEXT && mTable);
    }
    // For an object that leads to another level.
    ore::StringView targetLevel() const;    // 0x00760c0
    ore::StringView targetLocator() const;  // 0x0076150
};

// Another object of the level; it is looked up when it is asked for the first time.
struct LevelLink {
    std::shared_ptr<LevelActor> lock() const;  // 0x002ebe0
    void* _0;
    std::weak_ptr<Actor> mActor;
};

// The numbers and names that the level file keeps apart from the objects. What the functions return is a guess.
struct LevelTable {
    virtual void _0();
    virtual void _1();
    virtual void _2();
    virtual void _3();
    virtual void _4();
    virtual const uint64_t* actorId(int id) const;
    virtual void _6();
    virtual void _7();
    virtual void _8();
    virtual const float* point(int id) const;
    virtual const char* text(int id) const;
};
const std::string& ownText(const Actor::Argument& argument);  // 0x0035c30
inline ore::StringView LevelActor::text(const Argument& argument) const {
    if (mTable) return mTable->text(argument.mValue);
    if (argument.mType == Argument::OWN_TEXT) {
        return ownText(argument);
    }
    return {};
}
struct LevelPoint {
    nn::util::Vector3f position() const {
        const float* p = mTable->point(mId);
        return nn::util::Vector3f(p[0], p[1], p[2]);
    }
    char _00[0x1c];
    int mId;             // 0x1c
    LevelTable* mTable;  // 0x20
};

// What the level file says about an object.
struct LevelRecord {
    struct Link {
        char _00[0x10];
        int mId;  // 0x10
    };
    void setSwitch(long index) noexcept;  // 0x0022df0
    void resetSwitch(long index);  // 0x0022fd0
    // The links stand behind the record.
    const Link* links() const { return reinterpret_cast<const Link*>(this + 1); }
    char _00[0x90];
};

inline void LevelActor::setSwitch(int index, bool value) {
    event::LevelRecord* record = mRecord;
    if (static_cast<unsigned>(index) < 4) {
        if (value) record->setSwitch(index);
        else record->resetSwitch(index);
    }
}

// An actor as the parameters of an action name it.
struct ActorRef {
    ActorRef(const ActorRef& other);
    std::shared_ptr<struct NameOwner> mOwner;  // 0x00
    ore::StringView mName;         // 0x10
    std::shared_ptr<struct NameOwner> _20;     // 0x20
    ore::StringView _30;           // 0x30
};
// A camera animation of the game's files that belongs to an actor. Names are guesses, the animation itself is the SDK's.
struct CameraClip;
// Which values of a camera animation are used.
struct CameraControls {
    enum : int { LOOK_AT_DISTANCE = 1, ALWAYS = 2, NEAR_CLIP = 4, FAR_CLIP = 8, ASPECT_RATIO = 16 };
    CameraControls() : mBits(ALWAYS) {}
    CameraControls(const CameraControls& other) : mBits(other.mBits) {}
    void set(int bit, bool value) { if (value) mBits |= bit; }
    int mBits;
};

class EventActor;
std::shared_ptr<EventActor> findEventActor(FlowRunner* runner, const ActorRef& ref);                       // 0x102bf0
std::shared_ptr<EventActor> findEventActor(const std::shared_ptr<FlowOwner>& owner, const ActorRef& ref);  // 0x102b70
std::shared_ptr<LevelActor> findActor(FlowRunner* runner, const ActorRef& ref);                       // 0x102fc0
std::shared_ptr<LevelActor> findActor(const std::shared_ptr<FlowOwner>& owner, const ActorRef& ref);  // 0x102c70
nn::util::Vector3f linkedPoint(const std::shared_ptr<Actor>& actor, int index);                  // 0x0fb2d0
std::shared_ptr<LevelActor> linkedActor(const std::shared_ptr<Actor>& actor, int index);              // 0x103320

// What an actor does around a talk or an examination, one bit for each.
struct SequenceFlags {
    SequenceFlags(int bits) : mBits(bits) {}
    SequenceFlags(const SequenceFlags& other) : mBits(other.mBits) {}
    int mBits;
};

// The part of an actor that carries out the actions of a flow. All names are guesses, except those of the actions.
class EventActor : public std::enable_shared_from_this<EventActor> {
public:
    virtual int _v0() const;
    virtual void _v1();
    virtual ~EventActor();
    virtual void _v4();
    virtual void _v5();
    virtual void _v6();
    virtual void _v7();
    virtual void _v8();
    virtual void _v9();
    virtual void _v10();
    virtual void _v11();
    virtual void _v12();
    TYPE_INFO_ROOT(EventActor);

    // Name of a point of the actor, with its length.
    struct ShortName {
        operator ore::StringView() const { return ore::StringView(mText, mLength); }
        char mText[0x40];
        size_t mLength;  // 0x40
    };

    ActionHandler findAction(const ore::StringView* const& name);                                  // 0x1049a0
    bool findOwnAction(const ore::StringView& name, ActionHandler& action);

// 0x011a330 _ZN5event10EventActor8activateEv
    void activate() { mActor.lock()->enable(); }
// 0x0119ff0 _ZN5event10EventActor10deactivateEv
    void deactivate() { mActor.lock()->disable(); }
// 0x01012f0 _ZN5event10EventActor7destroyEv
    void destroy() {
        std::shared_ptr<Actor> actor = mActor.lock();
        if (isAlive(actor)) deactivate();
        _50b = true;
    }
    void resetAim() {
        if (mTurn) mTurn(false, nn::util::Vector3f::ConstantZero);
        mAim = nullptr;
        _490 = false;
        _500 = 0;
        _509 = true;
    }
    ActionResult setActorSwitch(const ActionArg& arg);        // 0x103500
    ActionResult setFlagFromArgument(const ActionArg& arg);   // 0x103ab0
    ActionResult setLevelFlagFromArgument(const ActionArg& arg);  // 0x1041e0
    void resetVelocity();                                                                          // 0x100db0

    ActionResult playAnimation(const ore::StringView& name, float blendTime);                      // 0x0f3bb0
    ActionResult talk(const ore::StringView& message, const ore::StringView& name, bool isClosed); // 0x0f6e00
    // Speeds are numbers in the flows; what they mean is not known yet.
    enum class Speed : uint8_t {};

    ActionResult moveTo(const nn::util::Vector3f& position, int speed, float timeOut) {
        if (!mMove) return nullptr;
        _509 = true;
        return mMove(position, static_cast<Speed>(speed), timeOut);
    }
    ActionResult moveTo(const std::shared_ptr<const Transform>& target, int speed, float distance, float timeOut);  // 0x1000a0
    ActionResult trailRail(const std::shared_ptr<LevelActor>& owner, long rail, int speed, float timeOut);    // 0x100840
    ActionResult aimActor(const std::shared_ptr<Actor>& target, float duration, bool withoutTurn, const ore::StringView& bone);  // 0x0fb790
    ActionResult playActorOriginCameraAnimation(const ActionArg& arg, const std::shared_ptr<LevelActor>& origin);  // 0x111b80
    ActionResult playCameraAnimation(const ActionArg& arg, const Place& origin, const ore::StringView& name,
                                     CameraControls controls, float chaseRatio);                                               // 0x111eb0
    ActionResult playCameraAnimation(const ActionArg& arg, uint8_t origin);                               // 0x113930

    ActionResult talk(const ore::StringView& message, bool isClosed) { return talk(message, mName, isClosed); }
    ActionResult playTailor(const ore::StringView& channel, bool restart, int index);              // 0x0f8430
    void stopTailor(const ore::StringView& channel, int index);                                    // 0x0f8e30
    void setTailorProperty(int property, const ore::StringView& value, int index);                 // 0x0f9530
    void setFacialExpression(const ore::StringView& expression);                                   // 0x0f9810
    ActionResult lookAt(float chaseRatio, float distanceOffset, int kind);                         // 0x0fa190
    ActionResult lookAtLinkedPoint(float chaseRatio, float distanceOffset, int kind, int point);   // 0x0faf70
    ActionResult aimPlayer(float duration, bool withoutTurn, const ore::StringView& bone);         // 0x0fb510
    ActionResult aimCompanion(float duration, bool withoutTurn, const ore::StringView& bone);      // 0x0feb70
    ActionResult aimLinkedActor(int index, float duration, bool withoutTurn, const ore::StringView& bone);  // 0x0feff0
    ActionResult aimCamera(float duration, bool withoutTurn);                                      // 0x0ff4a0
    ActionResult aimPosition(nn::util::Vector3f position, float duration, bool withoutTurn);       // 0x0fff30
    void warp(const nn::util::Vector3f& position);                                                 // 0x100360
    void warp(const nn::util::Vector3f& position, const nn::util::Quaternion& rotation);             // 0x100460
    ActionResult trailRail(long rail, int speed, float timeOut);                                   // 0x100610
    void setGravityEnable(bool enable);                                                            // 0x1009d0
    ActionResult genericTalk(SequenceFlags flags, float distanceOffset);                              // 0x101490
    ActionResult genericExamine(SequenceFlags flags, float distanceOffset, int lookAtMode);           // 0x102400
    ActionResult genericGimmick(bool cameraLookAt, float distanceOffset);                          // 0x102ae0

    char _018[0x28];
    unsigned mFlags;              // 0x040, as in SceneObject
    std::weak_ptr<Actor> mActor;  // 0x048
    char _058[8];
    std::function<ActionResult(const ore::StringView&, float)> mPlayAnimation;                    // 0x060
    // Shows an animation as a clip of a timeline: 0 begins, 1 goes on, 2 ends. The last value is the time in the clip.
    std::function<void(const ore::StringView&, float, uint8_t, float)> mShowAnimation;            // 0x090
    char _0c0[0xc0];
    std::function<ActionResult(const nn::util::Vector3f&, Speed, float)> mMove;  // 0x180
    char _1b0[0x30];
    std::function<ActionResult(const std::shared_ptr<LevelActor>&, long, Speed, float)> mTrailRail;  // 0x1e0
    std::function<void(const nn::util::Vector3f&, const nn::util::Quaternion&)> mWarp;                // 0x210
    std::function<void(bool)> mSetGravityEnable;                                                      // 0x240
    char _270[0x30];
    std::function<void(const bool&, const nn::util::Vector3f&)> mTurn;  // 0x2a0
    char _2d0[0x40];
    ShortName mName;  // 0x310
    char _358[0x108];
    std::function<void()> mAim;  // 0x460
    bool _490;
    char _491[0xf];
    std::function<std::shared_ptr<CameraClip>(const ore::StringView&)> mFindCameraClip;  // 0x4a0
    char _4d0[0x30];
    int _500;
    char _504[5];
    bool _509;
    bool _50a;
    bool _50b;
};

}  // namespace event
