#pragma once
#include <stdint.h>
#include <memory>
#include <vector>
#include "actor/Placement.h"
#include "nn/Vector3f.h"
#include "util/FixedString.h"
#include "util/TypeInfo.h"

namespace event {
struct LevelLink;
struct LevelPoint;
struct LevelTable;
struct LevelRecord;
}  // namespace event

// The point `local`, given relative to a place, in the world. Not exact yet: the game keeps the two halves of the scaled point apart.
inline nn::util::Vector3f pointAt(const Place& place, const nn::util::Vector3f& local) {
    nn::util::Vector3f offset = scaled(local, place.mScale);
    return nn::util::Vector3f(place.mPosition.mValue + rotate(place.mRotation.mValue, offset.mValue));
}

// Place of an object in the scene, relative to its parent. All names in this header are ours.
struct Transform {
    enum { FLAG_REMOVED = 0x40000000 };

    void* _0[8];
    unsigned mFlags;  // 0x40
    char _44[0x14];
    std::weak_ptr<Transform> mParent;  // 0x58
    char _68[0x18];
    nn::util::Vector3f mPosition;       // 0x80
    float mRotation[4];                 // 0x90
    nn::util::Vector3f mScale;          // 0xa0
    Place mWorld;                        // 0xb0
    bool mDirty;                        // 0xe0, the world values are out of date

    void markDirty();                                    // 0x0fb6b70
    void updateWorld() const;                            // 0x0fb63e0
    void setWorldPosition(const nn::util::Vector3f& position);  // 0x0fb6e00
    void setWorldRotation(const nn::util::Quaternion& rotation);  // 0x0fb73c0
    void setWorldScale(const nn::util::Vector3f& scale);  // 0x0fb7920
    const nn::util::Vector3f& worldScale() const noexcept {
        if (mDirty) updateWorld();
        return mWorld.mScale;
    }
    const nn::util::Vector3f& worldPosition() const noexcept {
        if (mDirty) updateWorld();
        return mWorld.mPosition;
    }
    const Place& world() const noexcept {
        if (mDirty) updateWorld();
        return mWorld;
    }
};

extern Place gDefaultPlace;  // 0x1cc6e10

// Anything that lives in the scene. The meaning of most virtual functions is not known yet.
struct ActorArgument;
class Actor {
public:
    Actor() {}
    explicit Actor(const ActorArgument& argument);  // 0x001bdb0
    virtual int _v0();   // 0x001da40
    virtual void _v1();  // 0x0fa7760
    virtual ~Actor();    // 0x001da50
    virtual void _v4();
    virtual void setUp();
    virtual void _v6();
    virtual void _v7();
    virtual void _v8();
    virtual void _v9();
    virtual void activeChanged();
    virtual void _v11();
    virtual void _v12();
    virtual bool isType(const TypeInfo* type) const;
    virtual void _v14();
    virtual void _v15();
    virtual void _v16();
    virtual void _v17();
    virtual void _v18();
    virtual void _v19();
    virtual void _v20();
    virtual void _v21();
    virtual void _v22();
    virtual void _v23();
    virtual void _v24();
    virtual void _v25();
    virtual void _v26();
    virtual void _v27();
    virtual void _v28();
    virtual void _v29();
    virtual void _v30();
    virtual void _v31();
    virtual void _v32();
    virtual void _v33();
    virtual void _v34();
    virtual void _v35();
    virtual void _v36();

    void remove();  // 0x0fac040

    const nn::util::Vector3f& worldScale() const noexcept {
        if (!mTransform) return gDefaultPlace.mScale;
        return mTransform->worldScale();
    }
    void setWorldPosition(const nn::util::Vector3f& position) {
        if (mTransform) mTransform->setWorldPosition(position);
    }
    void setWorldRotation(const nn::util::Quaternion& rotation) {
        if (mTransform) mTransform->setWorldRotation(rotation);
    }
    void setWorldScale(const nn::util::Vector3f& scale) {
        if (mTransform) mTransform->setWorldScale(scale);
    }

    enum : unsigned { FLAG_ACTIVE = 1, FLAG_ENABLED = 0x7, FLAG_READY = 0x10, FLAG_REMOVED = 0x40000000 };
    bool isActive() const { return (mFlags & (FLAG_REMOVED | FLAG_READY | FLAG_ENABLED)) == (FLAG_READY | FLAG_ENABLED); }
    void enable() noexcept {
        bool was = isActive();
        mFlags |= FLAG_ACTIVE;
        if (was != isActive()) activeChanged();
    }
    void disable() noexcept {
        bool was = isActive();
        mFlags &= ~FLAG_ACTIVE;
        if (was != isActive()) activeChanged();
    }
    const nn::util::Vector3f& worldPosition() const noexcept {
        if (!mTransform) return gDefaultPlace.mPosition;
        return mTransform->worldPosition();
    }
    std::shared_ptr<const Transform> transform() const { return mTransform; }
    const Place& world() const noexcept {
        if (!mTransform) return gDefaultPlace;
        return mTransform->world();
    }

    char _8[0x38];
    unsigned mFlags;  // 0x40, as in SceneObject
    std::weak_ptr<struct Scene> mScene;  // 0x48, the name is a guess
    char _58[0x28];
    std::shared_ptr<Transform> mTransform;  // 0x80
    char _90[0x2c];
    struct Argument {
        enum : uint8_t { FLAG = 3, TEXT = 4, OWN_TEXT = 5 };
        int mValue;
        uint8_t mType;
    } mArguments[8];  // 0x0bc, what the level file gives this object along
    char _fc[4];
    std::vector<event::LevelLink*> mLinks;    // 0x100, only for objects of the level file
    std::vector<event::LevelPoint*> mPoints;  // 0x118
    char _130[0x110];
    event::LevelTable* mTable;    // 0x240
    char _248[8];
    event::LevelRecord* mRecord;  // 0x250
    char _258[0x4c];
};

// The actors that events can name (enemies are no such objects). The name of the class is a guess.
class NamedActor : public Actor {
public:
    char _2a4[0xb4];
    FixedString<32> mEventName;     // 0x358, under which events know it, empty for most
    FixedString<32> mEventSubName;  // 0x380
};
