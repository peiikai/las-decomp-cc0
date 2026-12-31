// Locks a weak pointer and gives it out as a more special class, if the object is one.
// build: lto
#include "actor/std.h"
#include "actor/TypeInfo.h"

namespace per {
struct Target;
struct TargetType : TypeInfo { TargetType() {} bool derivesFrom(const TypeInfo* t) const override; };
struct Object {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual bool isKindOf(const TypeInfo* t) const;                     // 0x68
};
struct Target : Object { static const TypeInfo* type() { static const TargetType info; return &info; } };
template <class T> std::shared_ptr<T> cast(const std::shared_ptr<Object>& o) {
    const TypeInfo* type = T::type();
    if (o && o->isKindOf(type)) return std::static_pointer_cast<T>(o);
    return {};
}
struct Holder { void* _0; std::weak_ptr<Object> mObject; };

struct Locked {
    __attribute__((used)) explicit Locked(const Holder& h);
    std::shared_ptr<Target> mTarget;
};

// family 0x002ebe0 _ZN3per6LockedC2ERKNS_6HolderE
Locked::Locked(const Holder& h) : mTarget(cast<Target>(h.mObject.lock())) {}
}
