// Like create.cpp, for a class whose constructor also takes a shared pointer.
// build: lto
#include "actor/std.h"
#include "actor/Component.h"

struct Extra;
bool appendChild(Node* parent, Node* child);                        // 0x0fa9f10

namespace per {
struct Made : Class { Made(const NodeArg<Parent>&, std::shared_ptr<Extra>); };
__attribute__((noinline)) std::shared_ptr<Class> make(const NodeArg<Parent>& node, std::shared_ptr<Extra>& extra) {     // 0x02aa180
    return std::shared_ptr<Class>(new Made(node, std::move(extra)));
}

// family 0x02a9e60 _ZN3per6createEPK4NodeRK4NameRNSt3__110shared_ptrI5ExtraEE
__attribute__((noinline)) std::shared_ptr<Class> create(const Node* parent, const Name& name, std::shared_ptr<Extra>& extra) {
    if (!name.isValid()) return {};
    if (parent->hasChildNamed(name)) return {};
    NodeArg<Parent> arg(name, sharedFrom<Parent>(parent->weak_from()));
    std::shared_ptr<Class> obj = make(arg, extra);
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}

// family 0x02a9c20 _ZN3per3addEP4NodeRK4NameRNSt3__110shared_ptrI5ExtraEE
__attribute__((noinline)) std::shared_ptr<Class> add(Node* parent, const Name& name, std::shared_ptr<Extra>& extra) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    std::shared_ptr<Class> obj = create(parent, name, extra);
    if (!isAlive(obj)) return {};
    enter(ObjectManager::instance(), obj);
    if (parent->mFlags & ObjectFlags::cDead) destroy(obj.get());
    if (!appendChild(parent, obj.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

__attribute__((used)) void addTwo(Node* parent, const Name& name, std::shared_ptr<Extra>& extra) {   // some caller
    add(parent, name, extra);
    add(parent, name, extra);
    create(parent, name, extra);
}
}
