// Creating the part of an object: the functions of actor/Kid.h, here for the classes where the compiler put all of them into the caller.
// Names are guesses; offsets from the game.
#pragma once
#include "actor/Factory.h"
#include "actor/std.h"

bool addChild(Node* parent, Node* child);               // 0x0fa9f10

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
}
template <> __attribute__((noinline)) inline std::shared_ptr<per::Parent> sharedFrom(const std::weak_ptr<Object>& p) {       // 0x0021470
    return dynamicPointerCast<per::Parent>(std::shared_ptr<Object>(p));
}

namespace per {
struct View {
    const char* mData; size_t mLength;
    View(const char* s) : mData(s), mLength(__builtin_strlen(s)) {}
    View(const char* s, size_t n) : mData(s), mLength(n) {}
};

struct Part : Node {                                     // guess: the common base class of the parts
    using PartBase = Part; using Manager = ObjectManager; using Owner = Parent; using Before = Object;
    static bool isChildOf(const Node* parent, const std::shared_ptr<Object>& o) { return parent->isChild(o); }
    static std::shared_ptr<Owner> owner(const Node* parent) { return sharedFrom<Parent>(parent->weak_from()); }
    static void setUpNew(Object* p) { setUp(p); }
    static void enterNew(ObjectManager& m, const std::shared_ptr<Object>& o) { enter(m, o); }
};
inline bool isAlive(std::shared_ptr<Part> p) { return p && !(p->mFlags & ObjectFlags::cDead); }
// The same for classes whose functions had other run counts: the number tells them apart.
// ManagerOf is the ObjectManager itself (0x1cc6d98): its accessor also comes in two forms, by how rare the deletion of an old manager was.
template <int N> struct ManagerOf : ObjectManager {
    static void destroy(ManagerOf* p);           // 0xfacb00
    static ManagerOf& instance() {
        if (!sInstance) {
            sInstance.reset(new ManagerOf);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    static std::unique_ptr<ManagerOf, void (*)(ManagerOf*)> sInstance;
};
template <int N> struct ParentOf : Node { static const Type& type() { return TypeOf<ParentOf>::get(); } };
template <int N> __attribute__((noinline)) std::shared_ptr<ParentOf<N>> parentFrom(const std::weak_ptr<Object>& p) {      // 0x0021470
    return dynamicPointerCast<ParentOf<N>>(std::shared_ptr<Object>(p));
}
template <int N> struct BeforeOf : Object {};           // the child that a new one goes in front of: an Object, with counts of its own
template <int N, class Base> struct EntryOf : Base {     // Object or Node; what the manager takes is the Object
    using Manager = ManagerOf<N>; using Owner = ParentOf<N>; using Before = BeforeOf<N>;
    __attribute__((noinline)) static bool isChildOf(const Node* parent, std::shared_ptr<Before> o) {        // 0x0fa9780, Node::isChild
        return o && static_cast<Node*>(static_cast<Object*>(o.get()))->mParent.lock().get() == sharedFrom<Node>(parent->weak_from()).get();
    }
    // 0x0fae3a0, enter of actor/Factory.h: only what the caller sees of it.
    static void count(Manager&); static void enterObject(Manager&, EntryOf*);
    __attribute__((noinline)) static void enterNew(Manager& m, std::shared_ptr<EntryOf> o) { count(m); enterObject(m, o.get()); }
    static std::shared_ptr<Owner> owner(const Node* parent) { return parentFrom<N>(parent->weak_from()); }
    static void setUpNew(Object* p) {                    // setUp of actor/Factory.h
        if (!(p->mFlags & (ObjectFlags::cReady | ObjectFlags::cDead))) {
            p->enterLists();
            p->v4();
            if (!(p->mFlags & ObjectFlags::cDead)) p->mFlags |= ObjectFlags::cReady;
        }
    }
};
template <int N> struct PartOf : EntryOf<N, Node> { using PartBase = PartOf; };
template <int N> inline bool isAlive(std::shared_ptr<PartOf<N>> p) { return p && !(p->mFlags & ObjectFlags::cDead); }

// The same for objects that are not nodes (actor/SceneNode.h).
template <int N> struct ItemOf : EntryOf<N, Object> {
    using PartBase = ItemOf;
    bool isActive() const { return (this->mFlags & ObjectFlags::cActiveMask) == ObjectFlags::cActive; }
    void setParentActive(bool active) {
        bool was = isActive();
        if (active) this->mFlags |= ObjectFlags::cParentActive;
        else this->mFlags &= ~ObjectFlags::cParentActive;
        if (was != isActive()) this->v10();
    }
};
template <int N> inline bool isAlive(std::shared_ptr<ItemOf<N>> p) { return p && !(p->mFlags & ObjectFlags::cDead); }

template <class T, class... A> inline std::shared_ptr<T> newPart(const NodeArg<typename T::Owner>& arg, const A&... a) { return std::shared_ptr<T>(new T(arg, a...)); }
template <class T, class... A> inline std::shared_ptr<T> createPart(const Node* parent, const Name& name, const A&... a) {
    if (name.isValid()) goto next;
no: return {};
next:
    if (parent->hasChildNamed(name)) goto no;
    NodeArg<typename T::Owner> arg(name, T::owner(parent));
    std::shared_ptr<T> obj = newPart<T>(arg, a...);
    if (!per::isAlive(std::shared_ptr<typename T::PartBase>(obj))) return {};
    T::setUpNew(obj.get());
    if (!per::isAlive(std::shared_ptr<typename T::PartBase>(obj))) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}
template <class T, class... A> inline std::shared_ptr<T> appendPart(Node* parent, const Name& name, const A&... a) {
    if (!(parent->mFlags & ObjectFlags::cClosed)) goto open;
    return {};
open:
    std::shared_ptr<T> obj = createPart<T>(parent, name, a...);
    if (!per::isAlive(std::shared_ptr<typename T::PartBase>(obj))) return {};
    T::enterNew(T::Manager::instance(), obj);
    if (parent->mFlags & ObjectFlags::cDead) destroy(obj.get());
    if (!addChild(parent, obj.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}
// The new object goes in front of the child `before`; without one, `parent` must not have children yet.
#ifndef INSERTED_PART
#define INSERTED_PART inline                 // where the insertion was inlined before the link: __attribute__((always_inline)) inline
#endif
template <class T, class... A> INSERTED_PART std::shared_ptr<T> insertedPart(Node* parent, const Name& name, const std::shared_ptr<typename T::Before>& before, const A&... a) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    if (before && !T::isChildOf(parent, before)) return {};
    if (!before && parent->mFirstChild) return {};
    std::shared_ptr<T> obj = createPart<T>(parent, name, a...);
    if (!per::isAlive(std::shared_ptr<typename T::PartBase>(obj))) return {};
    T::enterNew(T::Manager::instance(), obj);
    if ((parent->mFlags & ObjectFlags::cDead) || (before && (before->mFlags & ObjectFlags::cDead))) destroy(obj.get());
    if (!parent->insertChild(obj.get(), before.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> insertPart(Node* parent, const Name& name, const std::shared_ptr<typename T::Before>& before, const A&... a) {
    return insertedPart<T>(parent, name, before, a...);
}
// Some caller; the function is called from two places so that it is not inlined.
template <class T, class... A> __attribute__((used)) void useInsertPart(Node* parent, const Name& name, const std::shared_ptr<typename T::Before>& before, const A&... a) {
    insertPart<T>(parent, name, before, a...); insertPart<T>(parent, name, before, a...);
}
}
