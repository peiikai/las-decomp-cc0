// build: lto
// Creates one kind of object as the last child of another object (0x3c460). The world's version is in families/actor/factory.cpp, the one that
// puts the child before a given one in families/actor/child.cpp.
#include "actor/Factory.h"
#include "actor/std.h"

bool addChild(Node* parent, Node* child);               // 0x0fa9f10

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
template <int N> struct Child : Node { enum { cNumber = N }; Child(const NodeArg<Parent>&); };
// 0x3c710 and others; written like create in families/actor/child.cpp, not matched
template <class T> __attribute__((noinline)) std::shared_ptr<T> createChild(const Node* parent, const Name& name) {
    if (!name.isValid() || parent->hasChildNamed(name)) return {};
    std::shared_ptr<T> obj = std::make_shared<T>(NodeArg<Parent>(name, sharedFrom<Parent>(parent->weak_from())));
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}
}
template <class T> __attribute__((noinline)) std::shared_ptr<T> appendChild(Node* parent, const Name& name) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    std::shared_ptr<T> obj = per::createChild<T>(parent, name);
    if (!isAlive(obj)) return {};
    enter(ObjectManager::instance(), obj);
    if (parent->mFlags & ObjectFlags::cDead) destroy(obj.get());
    if (!addChild(parent, obj.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}
__attribute__((used)) void appendTwo(Node* parent, const Name& a, const Name& b) { appendChild<per::Child<1>>(parent, a); appendChild<per::Child<1>>(parent, b); }


// Matched against the game (one address of each family):
// family 0x003c460 _Z11appendChildIN3per5ChildILi1EEEENSt3__110shared_ptrIT_EEP4NodeRK4Name
// family 0x00cebb0 _ZNSt3__120__shared_ptr_emplaceIN3per5ChildILi1EEENS_9allocatorIS3_EEE16__on_zero_sharedEv
