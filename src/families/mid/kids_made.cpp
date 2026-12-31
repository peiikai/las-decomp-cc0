// Appending and inserting a new child, as in actor/Kid.h: the classes whose functions had run counts of their own. The function that creates
// the object is not written here; which arguments it gets besides the parent and the name is not known. Names are guesses.
// build: lto
#include "actor/Part.h"

namespace per {
struct Setup;
template <int N> struct Child : PartOf<N> {};
template <class T, class... A> void createChildInto(__attribute__((noescape)) std::shared_ptr<T>* out, const Node* parent, const Name& name, const A&... a);
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> createChild(const Node* parent, const Name& name, const A&... a) {
    std::shared_ptr<T> made;
    createChildInto<T>(&made, parent, name, a...);
    return made;
}
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> appendChild(Node* parent, const Name& name, const A&... a) {
    if (!(parent->mFlags & ObjectFlags::cClosed)) goto open;
    return {};
open:
    std::shared_ptr<T> obj = createChild<T>(parent, name, a...);
    if (!per::isAlive(std::shared_ptr<typename T::PartBase>(obj))) return {};
    T::enterNew(T::Manager::instance(), obj);
    if (parent->mFlags & ObjectFlags::cDead) destroy(obj.get());
    if (!addChild(parent, obj.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> insertChild(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const A&... a) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    if (before && !parent->isChild(before)) return {};
    if (!before && parent->mFirstChild) return {};
    std::shared_ptr<T> obj = createChild<T>(parent, name, a...);
    if (!per::isAlive(std::shared_ptr<typename T::PartBase>(obj))) return {};
    T::enterNew(T::Manager::instance(), obj);
    if ((parent->mFlags & ObjectFlags::cDead) || (before && (before->mFlags & ObjectFlags::cDead))) destroy(obj.get());
    if (!parent->insertChild(obj.get(), before.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}
// Some caller; each function is called from two places so that it is not inlined.
template <class T, class... A> __attribute__((used)) void useAppend(Node* parent, const Name& name, const A&... a) {
    appendChild<T>(parent, name, a...); appendChild<T>(parent, name, a...); createChild<T>(parent, name, a...);
}
template <class T, class... A> __attribute__((used)) void useInsert(Node* parent, const Name& name, const std::shared_ptr<Object>& before, const A&... a) {
    insertChild<T>(parent, name, before, a...); insertChild<T>(parent, name, before, a...); createChild<T>(parent, name, a...);
}
// family 0x01c1290 _ZN3per11appendChildINS_5ChildILi21EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Child<21>>(Node*, const Name&);
// family 0x0a668b0 _ZN3per11appendChildINS_5ChildILi22EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Child<22>>(Node*, const Name&);
// family 0x0885aa0 _ZN3per11appendChildINS_5ChildILi24EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Child<24>>(Node*, const Name&);
// family 0x0290170 _ZN3per11appendChildINS_5ChildILi27EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Child<27>>(Node*, const Name&);
// family 0x07119e0 _ZN3per11appendChildINS_5ChildILi28EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Child<28>>(Node*, const Name&);
// family 0x093ddc0 _ZN3per11appendChildINS_5ChildILi29EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Child<29>>(Node*, const Name&);
// family 0x0bf4a50 _ZN3per11appendChildINS_5ChildILi30EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAppend<Child<30>>(Node*, const Name&);
// family 0x0a53b40 _ZN3per11insertChildINS_5ChildILi32EEEJNS_5SetupEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<32>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&);
// family 0x0ca63f0 _ZN3per11insertChildINS_5ChildILi33EEEJNS_5SetupEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<33>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&);
// family 0x0bb9670 _ZN3per11insertChildINS_5ChildILi34EEEJNS_5SetupES3_EEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<34>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&, const Setup&);
// family 0x0c4e230 _ZN3per11insertChildINS_5ChildILi35EEEJNS_5SetupES3_EEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<35>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&, const Setup&);
// family 0x0b53a70 _ZN3per11insertChildINS_5ChildILi36EEEJNS_5SetupES3_S3_EEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<36>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&, const Setup&, const Setup&);
// family 0x025fe90 _ZN3per11insertChildINS_5ChildILi38EEEJNS_5SetupES3_S3_EEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<38>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&, const Setup&, const Setup&);
// family 0x09636e0 _ZN3per11insertChildINS_5ChildILi39EEEJNS_5SetupES3_S3_EEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<39>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&, const Setup&, const Setup&);
// family 0x0b5eb00 _ZN3per11insertChildINS_5ChildILi40EEEJNS_5SetupES3_S3_EEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_I6ObjectEEDpRKT0_
template void useInsert<Child<40>>(Node*, const Name&, const std::shared_ptr<Object>&, const Setup&, const Setup&, const Setup&);
}
