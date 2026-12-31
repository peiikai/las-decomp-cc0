// build: lto
// Creates one kind of object as the child of another one, like create in actor/child.cpp, for classes where the pointer's
// destructor is inlined.
#include "actor/Factory.h"
#include "actor/std.h"

struct ArgA; struct ArgB;               // what the constructor of the class gets, not known

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
}
template <> __attribute__((noinline)) std::shared_ptr<per::Parent> sharedFrom(const std::weak_ptr<Object>& p) {       // 0x0021470
    return dynamicPointerCast<per::Parent>(std::shared_ptr<Object>(p));
}

namespace per {
// N separates the classes; they differ in how often their objects were created. The classes take nothing, or two more arguments.
template <int N> struct ChildPart : Node { template <class... A> ChildPart(const NodeArg<Parent>&, const A&...); };
template <class T, class... A> __attribute__((noinline)) inline std::shared_ptr<T> make(const NodeArg<Parent>& node, const A&... more) {     // 0x02f2780, 0x01c29a0, 0x003caa0
    return std::make_shared<T>(node, more...);
}

template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> createPart(const Node* parent, const Name& name, const A&... more) {
    if (!name.isValid()) return {};
    if (parent->hasChildNamed(name)) return {};
    NodeArg<Parent> arg(name, sharedFrom<Parent>(parent->weak_from()));
    std::shared_ptr<T> obj = make<T>(arg, more...);
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}
template <class T, class... A> __attribute__((used)) void createTwo(const Node* parent, const Name& name, const A&... more) {   // some caller
    createPart<T>(parent, name, more...);
    createPart<T>(parent, name, more...);
}
template void createTwo<ChildPart<1>>(const Node*, const Name&, const ArgA&, const ArgB&);
template void createTwo<ChildPart<2>>(const Node*, const Name&, const ArgA&, const ArgB&);
template void createTwo<ChildPart<3>>(const Node*, const Name&);
}
// family 0x02f23e0 _ZN3per10createPartINS_9ChildPartILi1EEEJ4ArgA4ArgBEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// family 0x01c2600 _ZN3per10createPartINS_9ChildPartILi2EEEJ4ArgA4ArgBEEENSt3__110shared_ptrIT_EEPK4NodeRK4NameDpRKT0_
// OPEN (which register keeps the reference during the second isAlive): 0x003c710 createPart with ChildPart<3>
