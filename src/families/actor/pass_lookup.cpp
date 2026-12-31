// The render passes of a drawn object, looked up by id through the object that owns them (which may be gone). Names are guesses.
#include "actor/std.h"
#include "actor/Ui.h"
namespace engine {
struct Pass;
struct RenderPass { __attribute__((noinline)) Pass* find(unsigned char id) const; };           // 0x0ffc760, src/engine/RenderPass.cpp
}

namespace per {
struct Technique { virtual bool isKindOf(const Type& t) const; };                               // its concrete type is asked for
struct PassTechnique : engine::RenderPass { static const Type& type() { return TypeOf<PassTechnique>::get(); } };
struct PassOwner {
#define SLOTS(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n(); virtual void e##n(); virtual void f##n(); virtual void g##n();
    SLOTS(0) SLOTS(1)
    virtual Technique* technique(int which);                                                    // 0x70
};
inline PassTechnique* passes(Technique* t) {
    const Type& wanted = PassTechnique::type();
    return t && t->isKindOf(wanted) ? (PassTechnique*)t : nullptr;
}

struct PassUser {
    char _0[0x58];
    std::weak_ptr<PassOwner> mDrawn;
    template <int ID> __attribute__((used)) engine::Pass* pass() const {
        auto drawn = mDrawn.lock();
        if (!drawn) return nullptr;
        return passes(drawn->technique(7))->find(ID);
    }
};
template engine::Pass* PassUser::pass<0x27>() const;
template engine::Pass* PassUser::pass<0x23>() const;
template engine::Pass* PassUser::pass<0x25>() const;
}
// family 0x1056040 _ZNK3per8PassUser4passILi39EEEPN6engine4PassEv
// family 0x10566f0 _ZNK3per8PassUser4passILi35EEEPN6engine4PassEv
// family 0x1056840 _ZNK3per8PassUser4passILi37EEEPN6engine4PassEv
