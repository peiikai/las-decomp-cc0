// The parts of the enemies that hurt others and that are hurt, for those that families/lib/damage.cpp does not have: the same
// functions with other numbers and a few more calls. The texts are from the game, all other names are guesses.
// build: lto
#include "actor/EnemyParts.h"
#include "nn/Vector3f.h"

namespace per {
struct Placed {                                                         // a component with a place of its own (Component in actor/Mover.h)
    char _0[0x80];
    nn::util::Vector3f mOffset;                                         // 0x80
    void moved();                                                       // 0x0fb6b70
    void setOffset(const nn::util::Vector3f& v) { mOffset = v; moved(); }
};

template <class T> std::shared_ptr<T> sharedThis(Object& o) { return dynamicPointerCast<T>(o.shared_from_this()); }       // 0x0212940, actor/shared_this.cpp

// What an enemy does then, bodies not written.
template <class E> struct Hits {
    static const char attack[], damage[];                               // the settings of the two parts
    static bool contact(const std::weak_ptr<E>&, const HitInfo&) noexcept;
    static void hit(const std::weak_ptr<E>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
    static Reaction react(const std::weak_ptr<E>&, const HitInfo&, const HitSource&) noexcept;
    static void damaged(const std::weak_ptr<E>&, const HitInfo&, const HitSource&) noexcept;
    static void touched(const std::weak_ptr<E>&, const HitInfo&, const HitSource&) noexcept;
};

struct GiantBubble : Node {
    static const Type& type() { return TypeOf<GiantBubble>::get(); }
    __attribute__((used)) void setUpDamage(const std::weak_ptr<GiantBubble>& self) noexcept;
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1000 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1000
    char _1010[0x30];
    std::shared_ptr<DamageComponent> mDamage;                          // 0x1040
};
void GiantBubble::setUpDamage(const std::weak_ptr<GiantBubble>& self) noexcept {
    SphereShape sphere(1.4f);
    ColliderParams shapes(sharedFrom<GiantBubble>(weak_from()), (ColliderSettings*)Hits<GiantBubble>::damage, mModel);
    shapes.addShape(sphere, "body");
    mDamage = createComponent<DamageComponent>(this, Name("GiantBubble:DmgColComp", 22), mModel, shapes);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<GiantBubble>::react(self, info, source); });
}

struct Pakkun : Node {
    static const Type& type() { return TypeOf<Pakkun>::get(); }
    __attribute__((used)) void setUpDamage(const std::weak_ptr<Pakkun>& self) noexcept;
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1010 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1010
    char _1020[0xc0];
    std::shared_ptr<DamageComponent> mDamage;                          // 0x10e0
};
void Pakkun::setUpDamage(const std::weak_ptr<Pakkun>& self) noexcept {
    SphereShape sphere(0.5f);
    ColliderParams shapes(sharedFrom<Pakkun>(weak_from()), (ColliderSettings*)Hits<Pakkun>::damage, mModel);
    shapes.addShape(sphere, "mouth_root");
    mDamage = createComponent<DamageComponent>(this, Name("Pakkun:DmgColComp", 17), mModel, shapes);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<Pakkun>::react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<Pakkun>::damaged(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<Pakkun>::touched(self, info, source); });
}

struct DemonPot : Node {
    static const Type& type() { return TypeOf<DemonPot>::get(); }
    __attribute__((used)) void setUpDamage(const std::weak_ptr<DemonPot>& self) noexcept;
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1000 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1000
    char _1010[0x128];
    std::shared_ptr<DamageComponent> mDamage;                          // 0x1138
};
void DemonPot::setUpDamage(const std::weak_ptr<DemonPot>& self) noexcept {
    SphereShape sphere(1.0f);
    ColliderParams shapes(sharedFrom<DemonPot>(weak_from()), (ColliderSettings*)Hits<DemonPot>::damage, mModel);
    shapes.addShape(sphere, "spine_a");
    mDamage = createComponent<DamageComponent>(this, Name("DemonPot:DmgColComp", 19), mModel, shapes);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<DemonPot>::react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<DemonPot>::damaged(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<DemonPot>::touched(self, info, source); });
    mDamage->setEnabled(true);
}

struct Minigler : Node {
    static const Type& type() { return TypeOf<Minigler>::get(); }
    __attribute__((used)) void setUpAttack(const std::weak_ptr<Minigler>& self) noexcept;
    __attribute__((used)) void setUpDamage(const std::weak_ptr<Minigler>& self) noexcept;
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1000 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1000
    char _1010[0x50];
    std::shared_ptr<AttackComponent> mAttack;                          // 0x1060
    std::shared_ptr<DamageComponent> mDamage;                          // 0x1070
};
void Minigler::setUpAttack(const std::weak_ptr<Minigler>& self) noexcept {
    SphereShape sphere(0.5f);
    AttackParams shapes(sharedFrom<Minigler>(weak_from()), (AttackSettings*)Hits<Minigler>::attack, mModel);
    shapes.addShape(sphere, "n_hara");
    mAttack = createComponent<AttackComponent>(this, Name("Minigler:AtkColComp", 19), mModel, shapes);
    mAttack->setName("Minigler:body_attack");
    mAttack->setCanHit([self](const HitInfo& info) { return Hits<Minigler>::contact(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { Hits<Minigler>::hit(self, kind, info, source); });
}
void Minigler::setUpDamage(const std::weak_ptr<Minigler>& self) noexcept {
    SphereShape sphere(0.6f);
    ColliderParams shapes(sharedFrom<Minigler>(weak_from()), (ColliderSettings*)Hits<Minigler>::damage, mModel);
    shapes.addShape(sphere, "n_hara");
    mDamage = createComponent<DamageComponent>(this, Name("Minigler:DmgColComp", 19), mModel, shapes);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<Minigler>::react(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<Minigler>::touched(self, info, source); });
}

struct PukuPuku : Node {
    static const Type& type() { return TypeOf<PukuPuku>::get(); }
    __attribute__((used)) void setUpAttack(const std::weak_ptr<PukuPuku>& self) noexcept;
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    char _88[0x1008 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1008
    char _1018[0xb0];
    std::shared_ptr<AttackComponent> mAttack;                          // 0x10c8
};
void PukuPuku::setUpAttack(const std::weak_ptr<PukuPuku>& self) noexcept {
    SphereShape sphere(0.5f);
    AttackParams shapes(sharedFrom<PukuPuku>(weak_from()), (AttackSettings*)Hits<PukuPuku>::attack, mModel);
    shapes.addShape(sphere, "n_hara");
    mAttack = createComponent<AttackComponent>(this, Name("PukuPuku:AtkColComp", 19), mModel, shapes);
    mAttack->setName("PukuPuku:body_attack");
    mAttack->setCanHit([self](const HitInfo& info) { return Hits<PukuPuku>::contact(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { Hits<PukuPuku>::hit(self, kind, info, source); });
}

struct Hiploop : Node {
    static const Type& type() { return TypeOf<Hiploop>::get(); }
    __attribute__((used)) void setUpAttack(const std::weak_ptr<Hiploop>& self) noexcept;
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    char _88[0x1000 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1000
    char _1010[0x70];
    std::shared_ptr<AttackComponent> mAttack;                          // 0x1080
};
void Hiploop::setUpAttack(const std::weak_ptr<Hiploop>& self) noexcept {
    SphereShape sphere1(0.6f);
    SphereShape sphere2(0.6f);
    AttackParams shapes(sharedFrom<Hiploop>(weak_from()), (AttackSettings*)Hits<Hiploop>::attack, mModel);
    shapes.addShape(sphere1, "n_hara");
    shapes.addShape(sphere2, "ss_head");
    mAttack = createComponent<AttackComponent>(this, Name("Hiploop:AtkColComp", 18), mModel, shapes);
    mAttack->setName("Hiploop:body_attack");
    mAttack->setCanHit([self](const HitInfo& info) { return Hits<Hiploop>::contact(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { Hits<Hiploop>::hit(self, kind, info, source); });
}

struct PotDemon : Node {
    static const Type& type() { return TypeOf<PotDemon>::get(); }
    __attribute__((used)) void setUpDamage(const std::weak_ptr<PotDemon>& self) noexcept;
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1000 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1000
    char _1010[0x310];
    std::shared_ptr<DamageComponent> mDamage;                          // 0x1320
};
void PotDemon::setUpDamage(const std::weak_ptr<PotDemon>& self) noexcept {
    SphereShape sphere(1.0f);
    ColliderParams shapes(sharedFrom<PotDemon>(weak_from()), (ColliderSettings*)Hits<PotDemon>::damage, mModel);
    shapes.addShape(sphere, "spine");
    mDamage = createComponent<DamageComponent>(this, Name("PotDemon:DmgColComp", 19), mModel, shapes);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<PotDemon>::react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<PotDemon>::damaged(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<PotDemon>::touched(self, info, source); });
}

struct Dodongo : Node {
    static const Type& type() { return TypeOf<Dodongo>::get(); }
    __attribute__((used)) void setUpDamage(const std::weak_ptr<Dodongo>& self) noexcept;
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1000 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1000
    char _1010[0x148];
    std::shared_ptr<DamageComponent> mDamage;                          // 0x1158
};
void Dodongo::setUpDamage(const std::weak_ptr<Dodongo>& self) noexcept {
    SphereShape sphere(1.0f);
    ColliderParams shapes(sharedFrom<Dodongo>(weak_from()), (ColliderSettings*)Hits<Dodongo>::damage, mModel);
    shapes.addShape(sphere);
    shapes.addShape(sphere, "body");
    mDamage = createComponent<DamageComponent>(this, Name("Dodongo:DmgColComp", 18), mModel, shapes);
    ((Placed*)mDamage.get())->setOffset({0, 1.0f, 0});
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<Dodongo>::react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<Dodongo>::damaged(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<Dodongo>::touched(self, info, source); });
}

struct ShadowGanon : Node {
    static const Type& type() { return TypeOf<ShadowGanon>::get(); }
    __attribute__((used)) void setUpAttack(const std::weak_ptr<ShadowGanon>& self);
    __attribute__((used)) void setUpDamage(const std::weak_ptr<ShadowGanon>& self);
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1240 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1240
    char _1250[0x110];
    std::shared_ptr<AttackComponent> mAttack;                          // 0x1360
    std::shared_ptr<DamageComponent> mDamage;                          // 0x1370
};
void ShadowGanon::setUpAttack(const std::weak_ptr<ShadowGanon>& self) {
    AttackParams shapes(sharedFrom<ShadowGanon>(weak_from()), (AttackSettings*)Hits<ShadowGanon>::attack, mModel);
    SphereShape sphere(1.25f);
    shapes.addShape(sphere, "n_hara");
    mAttack = createComponent<AttackComponent>(this, Name("AttackColComp", 13), mModel, shapes);
    mAttack->setName("EnemyShadowGanon:attack");
    mAttack->setEnabled(true);
    mAttack->setCanHit([self](const HitInfo& info) { return Hits<ShadowGanon>::contact(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { Hits<ShadowGanon>::hit(self, kind, info, source); });
}
void ShadowGanon::setUpDamage(const std::weak_ptr<ShadowGanon>& self) {
    ColliderParams shapes(sharedFrom<ShadowGanon>(weak_from()), (ColliderSettings*)Hits<ShadowGanon>::damage, mModel);
    SphereShape sphere(1.25f);
    shapes.addShape(sphere, "n_hara");
    mDamage = createComponent<DamageComponent>(this, Name("DamageColComp", 13), mModel, shapes);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<ShadowGanon>::react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<ShadowGanon>::damaged(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<ShadowGanon>::touched(self, info, source); });
}

struct DonPawn : Node {
    static const Type& type() { return TypeOf<DonPawn>::get(); }
    __attribute__((used)) void setUpAttack(const std::weak_ptr<DonPawn>& self);
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    char _88[0x13e0 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x13e0
    char _13f0[0x110];
    std::shared_ptr<AttackComponent> mAttack;                          // 0x1500
};
void DonPawn::setUpAttack(const std::weak_ptr<DonPawn>& self) {
    AttackParams shapes(sharedFrom<DonPawn>(weak_from()), (AttackSettings*)Hits<DonPawn>::attack, mModel);
    SphereShape sphere(0.85f);
    shapes.addShape(sphere, "n_hara");
    mAttack = createComponent<AttackComponent>(this, Name("DonPawn:AttackColComp", 21), mModel, shapes);
    mAttack->setName("EnemyDonPawn:body_attack");
    mAttack->setEnabled(true);
    mAttack->setCanHit([self](const HitInfo& info) { return Hits<DonPawn>::contact(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { Hits<DonPawn>::hit(self, kind, info, source); });
}

struct ShadowLanmola : Node {
    static const Type& type() { return TypeOf<ShadowLanmola>::get(); }
    __attribute__((used)) void setUpAttack(const std::weak_ptr<ShadowLanmola>& self);
    __attribute__((used)) void setUpDamage(const std::weak_ptr<ShadowLanmola>& self);
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x13c0 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x13c0
    char _13d0[0x250];
    std::shared_ptr<AttackComponent> mAttack;                          // 0x1620
    std::shared_ptr<DamageComponent> mDamage;                          // 0x1630
};
void ShadowLanmola::setUpAttack(const std::weak_ptr<ShadowLanmola>& self) {
    AttackParams shapes(sharedFrom<ShadowLanmola>(weak_from()), (AttackSettings*)Hits<ShadowLanmola>::attack, mModel);
    SphereShape sphere(0.6f);
    shapes.addShape(sphere, "n_hara");
    mAttack = createComponent<AttackComponent>(this, Name("AttackColComp", 13), mModel, shapes);
    mAttack->setName("EnemyShadowLanmola:body_attack");
    mAttack->setEnabled(false);
    mAttack->setCanHit([self](const HitInfo& info) { return Hits<ShadowLanmola>::contact(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { Hits<ShadowLanmola>::hit(self, kind, info, source); });
}
void ShadowLanmola::setUpDamage(const std::weak_ptr<ShadowLanmola>& self) {
    SphereShape sphere(0.75f);
    ColliderParams shapes(sharedFrom<ShadowLanmola>(weak_from()), (ColliderSettings*)Hits<ShadowLanmola>::damage, mModel);
    shapes.addShape(sphere, "n_hara");
    mDamage = createComponent<DamageComponent>(this, Name("DamageColComp", 13), mModel, shapes);
    mDamage->setEnabled(false);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<ShadowLanmola>::react(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<ShadowLanmola>::touched(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<ShadowLanmola>::damaged(self, info, source); });
}

struct ShadowAgahnim : Node {
    static const Type& type() { return TypeOf<ShadowAgahnim>::get(); }
    __attribute__((used)) void setUpAttack(const std::weak_ptr<ShadowAgahnim>& self);
    __attribute__((used)) void setUpDamage(const std::weak_ptr<ShadowAgahnim>& self);
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1400 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1400
    char _1410[0x1b0];
    std::shared_ptr<AttackComponent> mAttack;                          // 0x15c0
    std::shared_ptr<DamageComponent> mDamage;                          // 0x15d0
};
void ShadowAgahnim::setUpAttack(const std::weak_ptr<ShadowAgahnim>& self) {
    AttackParams shapes(sharedFrom<ShadowAgahnim>(weak_from()), (AttackSettings*)Hits<ShadowAgahnim>::attack, mModel);
    SphereShape sphere(0.5f);
    shapes.addShape(sphere, "n_hara");
    mAttack = createComponent<AttackComponent>(this, Name("ShadowAgahnimAttack", 19), mModel, shapes);
    mAttack->setName("ShadowAgahnim:body_attack");
    mAttack->setEnabled(true);
    ((Placed*)mAttack.get())->setOffset({0, 0.5f, 0});
    mAttack->setCanHit([self](const HitInfo& info) { return Hits<ShadowAgahnim>::contact(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { Hits<ShadowAgahnim>::hit(self, kind, info, source); });
}
void ShadowAgahnim::setUpDamage(const std::weak_ptr<ShadowAgahnim>& self) {
    SphereShape sphere(0.5f);
    ColliderParams shapes(sharedFrom<ShadowAgahnim>(weak_from()), (ColliderSettings*)Hits<ShadowAgahnim>::damage, mModel);
    shapes.addShape(sphere, "n_hara");
    mDamage = createComponent<DamageComponent>(this, Name("ShadowAgahnimDamage", 19), mModel, shapes);
    ((Placed*)mDamage.get())->setOffset({0, 0.5f, 0});
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<ShadowAgahnim>::react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<ShadowAgahnim>::damaged(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<ShadowAgahnim>::touched(self, info, source); });
}

struct BossBlob : Node {
    static const Type& type() { return TypeOf<BossBlob>::get(); }
    __attribute__((used)) void setUpDamage(const std::weak_ptr<BossBlob>& self);
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    char _88[0x1680 - 0x88];
    std::shared_ptr<Body> mModel;                                       // 0x1680
    char _1690[0x160];
    std::shared_ptr<DamageComponent> mDamage;                          // 0x17f0
};
void BossBlob::setUpDamage(const std::weak_ptr<BossBlob>& self) {
    SphereShape sphere(0.6f);
    ColliderParams shapes(sharedThis<BossBlob>(*this), (ColliderSettings*)Hits<BossBlob>::damage, mModel);
    shapes.addShape(sphere, "n_hara");
    mDamage = createComponent<DamageComponent>(this, Name("DamageColComp", 13), mModel, shapes);
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return Hits<BossBlob>::react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { Hits<BossBlob>::damaged(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { Hits<BossBlob>::touched(self, info, source); });
}

// A "StretchyGhost" is one of three kinds, with numbers of their own.
struct GhostSize { float _0, _4, mAttackRadius, mDamageRadius; };        // and more
// One of each for every kind: for 0x4c, for 0x4b and for the rest.
extern const char gAttack4c[], gAttack4b[], gAttack[];                  // 0x16f705c, 0x16f721c, 0x16f713c
extern const char gDamage4c[], gDamage4b[], gDamage[];                  // 0x16f7070, 0x16f7230, 0x16f7150
extern const GhostSize gSize4c, gSize4b, gSize;                         // 0x16f70f4, 0x16f72b4, 0x16f71d4
struct StretchyGhost : Node {
    static const Type& type() { return TypeOf<StretchyGhost>::get(); }
    template <class T> const T& ofKind(const T& a, const T& b, const T& rest) const { return mActorKind == 0x4c ? a : mActorKind == 0x4b ? b : rest; }
    const AttackSettings* attackSettings() const { return (const AttackSettings*)&ofKind(*gAttack4c, *gAttack4b, *gAttack); }
    const ColliderSettings* damageSettings() const { return (const ColliderSettings*)&ofKind(*gDamage4c, *gDamage4b, *gDamage); }
    const GhostSize& size() const { return ofKind(gSize4c, gSize4b, gSize); }
    __attribute__((used)) void setUpAttack() noexcept;
    __attribute__((used)) void setUpDamage() noexcept;
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); }
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
    // What it does then, bodies not written.
    static bool canHit(const std::weak_ptr<StretchyGhost>&, const HitInfo&) noexcept;
    static void hit(const std::weak_ptr<StretchyGhost>&, unsigned short, const HitInfo&, const HitSource&) noexcept;
    static Reaction react(const std::weak_ptr<StretchyGhost>&, const HitInfo&, const HitSource&) noexcept;
    static void hurt(const std::weak_ptr<StretchyGhost>&, const HitInfo&, const HitSource&) noexcept;
    static void guarded(const std::weak_ptr<StretchyGhost>&, const HitInfo&, const HitSource&) noexcept;

    char _88[0xa0 - 0x88];
    unsigned short mActorKind;                                          // 0xa0
    char _a2[0x14d0 - 0xa2];
    std::shared_ptr<Body> mBody;                                        // 0x14d0
    char _14e0[0x50];
    std::shared_ptr<AttackComponent> mAttack;                           // 0x1530
    std::shared_ptr<DamageComponent> mDamage;                           // 0x1540
};

void StretchyGhost::setUpAttack() noexcept {
    AttackParams shapes(sharedFrom<StretchyGhost>(weak_from()), attackSettings(), mBody);
    SphereShape sphere(size().mAttackRadius);
    shapes.addShape(sphere, "n_hara");
    mAttack = createComponent<AttackComponent>(this, Name("StretchyGhostAttack", 19), mBody, shapes);
    mAttack->setName("StretchyGhost:body_attack");
    mAttack->setEnabled(true);
    ((Placed*)mAttack.get())->setOffset({0, size().mAttackRadius, 0});
    std::weak_ptr<StretchyGhost> self = sharedFrom<StretchyGhost>(weak_from());
    mAttack->setCanHit([self](const HitInfo& info) { return canHit(self, info); });
    listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) { hit(self, kind, info, source); });
}

void StretchyGhost::setUpDamage() noexcept {
    SphereShape sphere(size().mDamageRadius);
    ColliderParams shapes(sharedFrom<StretchyGhost>(weak_from()), damageSettings(), mBody);
    shapes.addShape(sphere, "n_hara");
    mDamage = createComponent<DamageComponent>(this, Name("StretchyGhostDamage", 19), mBody, shapes);
    ((Placed*)mDamage.get())->setOffset({0, size().mDamageRadius, 0});
    std::weak_ptr<StretchyGhost> self = sharedFrom<StretchyGhost>(weak_from());
    mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction { return react(self, info, source); });
    listenHurt([self](const HitInfo& info, const HitSource& source) { hurt(self, info, source); });
    listenGuarded([self](const HitInfo& info, const HitSource& source) { guarded(self, info, source); });
    mDamage->setEnabled(false);
}
// Every enemy also enters the list of its kind (families/lib/enter.cpp); the second use keeps sharedFrom a function of its own.
template <class T> __attribute__((used)) void enterList(T* me, ObjectManager& manager) { manager.enterNone(sharedFrom<T>(me->weak_from())); }
#define USE(T) template void enterList(T*, ObjectManager&);
USE(GiantBubble) USE(Pakkun) USE(DemonPot) USE(Minigler) USE(PukuPuku) USE(Hiploop) USE(PotDemon) USE(Dodongo) USE(ShadowGanon) USE(DonPawn) USE(ShadowLanmola) USE(ShadowAgahnim)
__attribute__((used)) void useBossBlob(std::shared_ptr<BossBlob>& r, Object& a, Object& b) { r = sharedThis<BossBlob>(a); r = sharedThis<BossBlob>(b); }
__attribute__((used)) void castBossBlob(std::shared_ptr<BossBlob>& r, const std::shared_ptr<Object>& p) { r = dynamicPointerCast<BossBlob>(p); }
}
// family 0x03728b0 _ZN3per11GiantBubble11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x05607b0 _ZN3per6Pakkun11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x0600a60 _ZN3per8DemonPot11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x050a400 _ZN3per8Minigler11setUpAttackERKNSt3__18weak_ptrIS0_EE
// family 0x050a950 _ZN3per8Minigler11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x0610430 _ZN3per8PukuPuku11setUpAttackERKNSt3__18weak_ptrIS0_EE
// family 0x03d5da0 _ZN3per7Hiploop11setUpAttackERKNSt3__18weak_ptrIS0_EE
// family 0x05e3dc0 _ZN3per8PotDemon11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x031d1f0 _ZN3per7Dodongo11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x0683d50 _ZN3per11ShadowGanon11setUpAttackERKNSt3__18weak_ptrIS0_EE
// family 0x06842b0 _ZN3per11ShadowGanon11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x033cc40 _ZN3per7DonPawn11setUpAttackERKNSt3__18weak_ptrIS0_EE
// family 0x0692260 _ZN3per13ShadowLanmola11setUpAttackERKNSt3__18weak_ptrIS0_EE
// family 0x06927c0 _ZN3per13ShadowLanmola11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x0647b50 _ZN3per13ShadowAgahnim11setUpAttackERKNSt3__18weak_ptrIS0_EE
// family 0x06480c0 _ZN3per13ShadowAgahnim11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x0216df0 _ZN3per8BossBlob11setUpDamageERKNSt3__18weak_ptrIS0_EE
// family 0x06e7e00 _ZN3per13StretchyGhost11setUpAttackEv
// family 0x06e77d0 _ZN3per13StretchyGhost11setUpDamageEv
