// Creates a component and adds it to its parent, behind the children that are already there.
// build: lto
#include "actor/std.h"
#include "actor/Component.h"

bool appendChild(Node* parent, Node* child);                        // 0x0fa9f10

namespace per {
__attribute__((noinline)) std::shared_ptr<Class> make(const NodeArg<Parent>& node) { return std::shared_ptr<Class>(new Class(node)); }

// One of several forms, see create.cpp and create_with.cpp.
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

// family 0x02a9c20 _ZN3per3addEP4NodeRK4Name
__attribute__((noinline)) std::shared_ptr<Class> add(Node* parent, const Name& name) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    std::shared_ptr<Class> obj = create(parent, name);
    if (!isAlive(obj)) return {};
    enter(ObjectManager::instance(), obj);
    if (parent->mFlags & ObjectFlags::cDead) destroy(obj.get());
    if (!appendChild(parent, obj.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

__attribute__((used)) void addTwo(Node* parent, const Name& name) {   // some caller
    add(parent, name);
    add(parent, name);
    create(parent, name);
}
}
