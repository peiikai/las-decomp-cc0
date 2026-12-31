// Creates one kind of component under a name on another object. The class takes nothing but its place.
// build: lto
#include "actor/std.h"
#include "actor/Component.h"

namespace per {

// 0x08a2800, matched for every object size in make.cpp. Here only so that the compiler knows what it calls.
__attribute__((noinline)) std::shared_ptr<Class> make(const NodeArg<Parent>& node) { return std::shared_ptr<Class>(new Class(node)); }

// family 0x08a24e0 _ZN3per6createEPK4NodeRK4Name
__attribute__((noinline)) std::shared_ptr<Class> create(const Node* parent, const Name& name) {
    if (!name.isValid()) return {};
    if (parent->hasChildNamed(name)) return {};
    NodeArg<Parent> arg(name, sharedFrom<Parent>(parent->weak_from()));
    std::shared_ptr<Class> obj = make(arg);
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}

__attribute__((used)) void addTwo(Node* parent, const Name& name) {   // some caller
    create(parent, name);
    create(parent, name);
}
}
