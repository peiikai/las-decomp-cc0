// Things that fly (a feather, the shots of two enemies) set up the part through which they are hit: a sphere that hangs on no
// bone. The same as in attack_shapes.cpp otherwise. The texts are from the game, all other names are guesses.
// build: lto
#include "actor/EnemyParts.h"

namespace per {
template <int N> struct Shot : Node {
    static const Type& type() { return TypeOf<Shot>::get(); }
    static const char sSettings[];
    static Name title();
    static Reaction react(const std::weak_ptr<Shot>&, const HitInfo&, const HitSource&) noexcept;
    // 0x80: Factory.h has the first child as a plain pointer
    const std::shared_ptr<Object>& firstChild() const { return *(const std::shared_ptr<Object>*)&mFirstChild; }

    char _88[0x308 - 0x88];
    std::shared_ptr<DamageComponent> mDamage;    // 0x308
    __attribute__((used)) void setUpDamage(const std::weak_ptr<Shot>& self) noexcept {
        SphereShape sphere(0.6f);
        ColliderParams shapes(sharedFrom<Shot>(weak_from()), (const ColliderSettings*)sSettings, nullptr);
        shapes.addShape(sphere);
        mDamage = createComponent<DamageComponent>(this, title(), firstChild(), shapes);
        mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return react(self, info, source); });
    }
};
template <> Name Shot<0>::title() { return Name("AlbFeather:DmgColComp", 21); }
template <> Name Shot<1>::title() { return Name("EyegoreShot:DmgColComp", 22); }
template <> Name Shot<2>::title() { return Name("FaceLampFire:DmgColComp", 23); }
template struct Shot<0>;
template struct Shot<1>;
template struct Shot<2>;
template <class T> __attribute__((used)) void enterList(T* me, ObjectManager& manager) { manager.enterNone(sharedFrom<T>(me->weak_from())); }
template void enterList(Shot<0>*, ObjectManager&);
template void enterList(Shot<1>*, ObjectManager&);
template void enterList(Shot<2>*, ObjectManager&);
}
// family 0x0a5f860 _ZN3per4ShotILi0EE11setUpDamageERKNSt3__18weak_ptrIS1_EE
