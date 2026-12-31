#pragma once
// The base of the small objects that hang below another one and do one job for it, with everything that is destroyed inlined.
// lib/actor.h and actor/Factory.h have the same base classes as the factories see them. All names are guesses; offsets from the game.
#include "lib/actor.h"
#include <string.h>
#include <stdexcept>

ObjectManager& objectManager();                  // in lib/manager.cpp: its body comes in at link time, after the destructors were inlined into each other

struct NameRef { const char* text; size_t length; };

struct ShortName {                               // like engine/FixedString.h, but made from a text with a known length
    ShortName() : mText(), mLength(0) {}
    void assign(const NameRef& name) {
        size_t length = name.length;
        if (length >= sizeof mText) throw std::invalid_argument("エンティティ名が長すぎます.");
        mLength = length;
        if (length) memcpy(mText, name.text, length);
        mText[mLength] = '\0';
    }
    char mText[32];
    size_t mLength;
};

struct BaseObject : std::enable_shared_from_this<BaseObject> {       // vtable 0x1c313e8
    struct Place { NameRef name; bool active; };
    BaseObject(const Place& place);                          // 0xfab9d0
    virtual int getListPriority() const noexcept;            // 0x3dfb0
    virtual void v1() = 0;
    virtual ~BaseObject() {}                                 // 0x3df40
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void onActiveChanged();                          // 0x50

    enum : unsigned { cIsActive = 1, cIsReady = 8, cActive = 0x17, cDead = 0x40000000 };
    bool isActive() const { return (mFlags & (cDead | cActive)) == cActive; }
    void setActive(bool active) noexcept {
        bool was = isActive();
        if (active) mFlags |= cIsActive;
        else mFlags &= ~cIsActive;
        bool now = isActive();
        if (was != now) onActiveChanged();
    }

    ShortName mName;                          // 0x18
    unsigned mFlags;                                         // 0x40
};

struct Behavior : BaseObject {                               // vtable 0x1c31358
    struct Place : BaseObject::Place { std::shared_ptr<BaseObject> parent; };
    Behavior(const Place& place) : BaseObject(place), mParent(std::shared_ptr<BaseObject>(place.parent)) {}
    void v1() override;                                      // 0xfab680
    ~Behavior() override {                                   // 0x3dfc0
        ObjectManager& manager = objectManager();
        if (mFlags & cIsReady) manager.mEntered--;
    }
    std::weak_ptr<BaseObject> mParent;                       // 0x48
};
