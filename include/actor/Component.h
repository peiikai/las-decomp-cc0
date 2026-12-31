// What the functions that create a component under a name share. Include "actor/std.h" first; the source must be built with LTO.
#pragma once
#include "actor/Factory.h"

namespace per { struct Class; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Class>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // 0x08a2480
}}

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
}
template <> __attribute__((noinline)) std::shared_ptr<per::Parent> sharedFrom(const std::weak_ptr<Object>& p) {       // 0x0021470, kept as a function
    return dynamicPointerCast<per::Parent>(std::shared_ptr<Object>(p));
}

namespace per {
struct Class : Node { Class(const NodeArg<Parent>&); };        // the real size differs, see make.cpp
}
// The constructor for a plain pointer, which also makes the object's weak pointer point to itself (0x08a29b0, matched in
// actor/shared_object.cpp). It is repeated here because the compiler uses what it knows about it.
template <> template <> __attribute__((noinline)) inline std::shared_ptr<per::Class>::shared_ptr(per::Class* p, __nat) : __ptr_(p) {
    typedef __shared_ptr_pointer<per::Class*, default_delete<per::Class>, allocator<per::Class>> Block;
    __cntrl_ = new Block(p, default_delete<per::Class>(), allocator<per::Class>());
    std::weak_ptr<Object>* e = p ? &p->weak_from() : nullptr;
    if (e && e->expired()) *e = std::shared_ptr<Object>(*this, p);
}
