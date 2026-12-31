// The components through which an enemy is hurt and hurts others, and the function that creates them. Moved here as they stand in
// families/lib/damage.cpp, which can include this header too. Build with LTO.
#pragma once
#include "actor/std.h"
#include "lib/damage.h"

struct HitInfo; struct HitSource;                // what the callbacks get, not known
struct Reaction { unsigned char kind = 3, detail = 0; };
typedef std::function<void(const HitInfo&, const HitSource&)> HitCallback;

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
}
template <> __attribute__((noinline)) std::shared_ptr<per::Parent> sharedFrom(const std::weak_ptr<Object>& p) {       // 0x0021470
    return dynamicPointerCast<per::Parent>(std::shared_ptr<Object>(p));
}

namespace per {
struct DamageComponent : Node {                  // 0x4b0 bytes, vtable 0x1b5b8b0
    DamageComponent(const NodeArg<Parent>& node, const ColliderParams& params);          // 0x00e0f70
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
    virtual void setEnabled(bool on) noexcept;         // 0xa8
    char _88[0x330 - 0x88];
    std::function<Reaction(const HitInfo&, const HitSource&)> mOnHit;                    // 0x330
    char _360[0x10];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mHurt;                // 0x370
    char _380[0x48];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mGuarded;             // 0x3c8
    char _3d8[0x4b0 - 0x3d8];
    void setOnHit(const std::function<Reaction(const HitInfo&, const HitSource&)>& call) { mOnHit = call; }
};
static_assert(sizeof(DamageComponent) == 0x4b0, "");

struct AttackComponent : Node {                  // 0xf140 bytes, vtable 0x1b5aef8
    AttackComponent(const NodeArg<Parent>& node, const AttackParams& params);            // 0x00cecf0
    virtual void setName(const char* name) noexcept;   // 0x80: which attack it is, like "Kuribo:body_attack"
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
    virtual void setEnabled(bool on) noexcept;         // 0xa8
    char _88[0xf088 - 0x88];
    std::shared_ptr<Event<void(unsigned short, const HitInfo&, const HitSource&)>> mHit; // 0xf088
    char _f098[0xf0d0 - 0xf098];
    std::function<bool(const HitInfo&)> mCanHit; // 0xf0d0
    char _f100[0x40];
    void setCanHit(const std::function<bool(const HitInfo&)>& call) { mCanHit = call; }
};
static_assert(sizeof(AttackComponent) == 0xf140, "");

// Creates a component as a child of `parent`, like create and createChild in actor/child.cpp.
template <class C, class P> std::shared_ptr<C> makeComponent(const Node* parent, const Name& name, const P& params) {
    if (!name.isValid()) return {};
    if (parent->hasChildNamed(name)) return {};
    NodeArg<Parent> arg(name, sharedFrom<Parent>(parent->weak_from()));
    std::shared_ptr<C> obj(new C(arg, params));
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}

// 0x00869f0, 0x0043220: not matched, all instructions fit but the order of the rare blocks does not
template <class C, class P> __attribute__((noinline)) std::shared_ptr<C> createComponent(Node* parent, Name name, std::shared_ptr<Object> before, const P& params) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    if (before && !parent->isChild(before)) return {};
    if (!before && parent->mFirstChild) return {};
    std::shared_ptr<C> obj = makeComponent<C>(parent, name, params);
    if (!isAlive(obj)) return {};
    enter(ObjectManager::instance(), obj);
    if ((parent->mFlags & ObjectFlags::cDead) || (before && (before->mFlags & ObjectFlags::cDead))) destroy(obj.get());
    if (!parent->insertChild(obj.get(), before.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

}
