// Creates one kind of object as the child of another object and hands it to the manager. The game has these three functions once for each
// class made this way, about 180 of them (tools/gen_children.py). Names are guesses; offsets from the game.
#pragma once
#include "actor/Factory.h"
#include "actor/std.h"

bool addChild(Node* parent, Node* child);               // 0x0fa9f10

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
}
template <> __attribute__((noinline)) std::shared_ptr<per::Parent> sharedFrom(const std::weak_ptr<Object>& p) {       // 0x0021470
    return dynamicPointerCast<per::Parent>(std::shared_ptr<Object>(p));
}

namespace per {
template <int N> struct More;                                       // an object the constructor of the class gets, not known
template <class A> struct Pass { using type = A; };                 // numbers go to the constructor by value, objects by reference
template <int N> struct Pass<More<N>> { using type = const More<N>&; };
template <class... A> struct Taking {};                              // tells the constructors of one class apart
// One class of children. The number only tells apart classes whose functions had different run counts.
template <int N> struct Kid : Node { template <class... A> Kid(Taking<A...>, const NodeArg<Parent>&, typename Pass<A>::type...); };

template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> makeKid(const NodeArg<Parent>& node, const A&... a) {
    return std::make_shared<T>(Taking<A...>(), node, a...);
}

// A new object below `parent`, or nothing when the name is not usable or taken. The game's code has the empty answer before the second
// test, as `goto` gives it; the real source may be a macro. The same in appendKid.
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> createKid(const Node* parent, const Name& name, const A&... a) {
    if (name.isValid()) goto next;
no: return {};
next:
    if (parent->hasChildNamed(name)) goto no;
    NodeArg<Parent> arg(name, sharedFrom<Parent>(parent->weak_from()));
    std::shared_ptr<T> obj = makeKid<T>(arg, a...);
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}

// The new object becomes the last child.
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> appendKid(Node* parent, const Name& name, const A&... a) {
    if (!(parent->mFlags & ObjectFlags::cClosed)) goto open;
    return {};
open:
    std::shared_ptr<T> obj = createKid<T>(parent, name, a...);
    if (!isAlive(obj)) return {};
    enter(ObjectManager::instance(), obj);
    if (parent->mFlags & ObjectFlags::cDead) destroy(obj.get());
    if (!addChild(parent, obj.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

// The new object goes in front of the child `before`; without one, `parent` must not have children yet.
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> insertKid(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const A&... a) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    if (before && !parent->isChild(before)) return {};
    if (!before && parent->mFirstChild) return {};
    std::shared_ptr<T> obj = createKid<T>(parent, name, a...);
    if (!isAlive(obj)) return {};
    enter(ObjectManager::instance(), obj);
    if ((parent->mFlags & ObjectFlags::cDead) || (before && (before->mFlags & ObjectFlags::cDead))) destroy(obj.get());
    if (!parent->insertChild(obj.get(), before.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

// Some caller; each function is called from two places so that it is not inlined.
template <class T, class... A> __attribute__((used)) void useCreate(Node* parent, const Name& name, const A&... a) { createKid<T>(parent, name, a...); createKid<T>(parent, name, a...); }
template <class T, class... A> __attribute__((used)) void useAppend(Node* parent, const Name& name, const A&... a) { appendKid<T>(parent, name, a...); appendKid<T>(parent, name, a...); }
template <class T, class... A> __attribute__((used)) void useInsert(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const A&... a) {
    insertKid<T>(parent, name, before, a...); insertKid<T>(parent, name, before, a...);
}
}
