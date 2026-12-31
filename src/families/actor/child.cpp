// Creates one kind of object as the child of another object.
// build: lto
#include "actor/Factory.h"
#include "actor/std.h"

struct ArgA; struct ArgB;               // what the constructor of the class gets, not known

namespace per { struct Class; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Class>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // 0x0058730
}}

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
}
template <> __attribute__((noinline)) std::shared_ptr<per::Parent> sharedFrom(const std::weak_ptr<Object>& p) {       // 0x0021470, kept as a function
    return dynamicPointerCast<per::Parent>(std::shared_ptr<Object>(p));
}

namespace per {
struct Class : Node { Class(const NodeArg<Parent>&, const ArgA&, const ArgB&); };
__attribute__((noinline)) inline std::shared_ptr<Class> make(const NodeArg<Parent>& node, const ArgA& a, const ArgB& b) {     // 0x0058ac0
    return std::make_shared<Class>(node, a, b);
}

// family 0x0058790 _ZN3per6createEPK4NodeRK4NameRK4ArgARK4ArgB
__attribute__((noinline)) std::shared_ptr<Class> create(const Node* parent, const Name& name, const ArgA& a, const ArgB& b) {
    if (!name.isValid()) return {};
    if (parent->hasChildNamed(name)) return {};
    NodeArg<Parent> arg(name, sharedFrom<Parent>(parent->weak_from()));
    std::shared_ptr<Class> obj = make(arg, a, b);
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}

// family 0x0058400 _ZN3per11createChildEP4NodeRK4NameRKNSt3__110shared_ptrI6ObjectEERK4ArgARK4ArgB
__attribute__((noinline)) std::shared_ptr<Class> createChild(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const ArgA& a, const ArgB& b) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    if (before && !parent->isChild(before)) return {};
    if (!before && parent->mFirstChild) return {};
    std::shared_ptr<Class> obj = create(parent, name, a, b);
    if (!isAlive(obj)) return {};
    enter(ObjectManager::instance(), obj);
    if ((parent->mFlags & ObjectFlags::cDead) || (before && (before->mFlags & ObjectFlags::cDead))) destroy(obj.get());
    if (!parent->insertChild(obj.get(), before.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

__attribute__((used)) void addTwo(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const ArgA& a, const ArgB& b) {   // some caller
    createChild(parent, name, before, a, b);
    createChild(parent, name, before, a, b);
}
}
