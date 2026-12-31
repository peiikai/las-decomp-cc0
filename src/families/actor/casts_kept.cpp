// Casts between shared and weak pointers that the game keeps as functions of their own. Names are guesses.
// build: lto
#include "actor/std.h"
#include "actor/TypeInfo.h"
#define KEEP __attribute__((used))

namespace per {
template <class Of> struct Info : TypeInfo { Info() {} bool derivesFrom(const TypeInfo* t) const override; };

// Another family of classes, whose type check comes earlier in the vtable.
struct Service {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool isKindOf(const TypeInfo* t) const;                     // 0x28
};
struct Special : Service { static const TypeInfo* type() { static const Info<Special> info; return &info; } };

template <class T, class From> std::shared_ptr<T> cast(const std::shared_ptr<From>& o) {
    From* p = o.get();
    const TypeInfo* type = T::type();
    if (p && p->isKindOf(type)) return std::shared_ptr<T>(o, static_cast<T*>(p));
    return std::shared_ptr<T>();
}
template <class T, class From> __attribute__((noinline)) static std::shared_ptr<T> sharedFrom(const std::weak_ptr<From>& p) {
    return cast<T>(std::shared_ptr<From>(p));
}

struct ServiceUser { void* _0; std::weak_ptr<Service> mSelf; void* _18; };
void use(const std::shared_ptr<Special>& p);
KEEP void useSelf(ServiceUser* u) { use(sharedFrom<Special>(u->mSelf)); }
KEEP void useSelfTwice(ServiceUser* u) { use(sharedFrom<Special>(u[0].mSelf)); use(sharedFrom<Special>(u[1].mSelf)); }

struct Assigned;
KEEP void keep(std::shared_ptr<Assigned>* a, const std::shared_ptr<Assigned>* b) { *a = *b; }
KEEP void keepTwo(std::shared_ptr<Assigned>* a, const std::shared_ptr<Assigned>* b) { a[0] = b[0]; a[1] = b[1]; }
}
// family 0x082ed80 _ZN3perL10sharedFromINS_7SpecialENS_7ServiceEEENSt3__110shared_ptrIT_EERKNS3_8weak_ptrIT0_EE
// family 0x014c0f0 _ZN3per4keepEPNSt3__110shared_ptrINS_8AssignedEEEPKS3_
