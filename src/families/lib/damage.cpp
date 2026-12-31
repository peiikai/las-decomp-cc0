// build: lto
// Enemies set up the component through which they are hurt and the one with which they hurt others: a sphere at one of
// their bones and a few callbacks.
#include "actor/std.h"
#include "lib/damage.h"

#define KEEP __attribute__((used))

struct HitInfo; struct HitSource;                // what the callbacks get, not known
struct Reaction { unsigned char kind = 3, detail = 0; };
typedef std::function<void(const HitInfo&, const HitSource&)> HitCallback;

namespace per {
struct Parent : Node { static const Type& type() { return TypeOf<Parent>::get(); } };
}
template <> __attribute__((noinline)) std::shared_ptr<per::Parent> sharedFrom(const std::weak_ptr<Object>& p) {       // 0x0021470
    return dynamicPointerCast<per::Parent>(std::shared_ptr<Object>(p));
}

namespace per {
struct DamageComponent : Node {                  // 0x4b0 bytes, vtable 0x1b5b8b0
    DamageComponent(const NodeArg<Parent>& node, const ColliderParams& params);          // 0x00e0f70
    char _88[0x330 - 0x88];
    std::function<Reaction(const HitInfo&, const HitSource&)> mOnHit;                    // 0x330
    char _360[0x10];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mHurt;                // 0x370
    char _380[0x48];
    std::shared_ptr<Event<void(const HitInfo&, const HitSource&)>> mGuarded;             // 0x3c8
    char _3d8[0x4b0 - 0x3d8];
    void setOnHit(const std::function<Reaction(const HitInfo&, const HitSource&)>& call) { mOnHit = call; }
};
static_assert(sizeof(DamageComponent) == 0x4b0, "");

struct AttackComponent : Node {                  // 0xf140 bytes, vtable 0x1b5aef8
    AttackComponent(const NodeArg<Parent>& node, const AttackParams& params);            // 0x00cecf0
    virtual void setName(const char* name) noexcept;   // 0x80: which attack it is, like "Kuribo:body_attack"
    char _88[0xf088 - 0x88];
    std::shared_ptr<Event<void(unsigned short, const HitInfo&, const HitSource&)>> mHit; // 0xf088
    char _f098[0xf0d0 - 0xf098];
    std::function<bool(const HitInfo&)> mCanHit; // 0xf0d0
    char _f100[0x40];
    void setCanHit(const std::function<bool(const HitInfo&)>& call) { mCanHit = call; }
};
static_assert(sizeof(AttackComponent) == 0xf140, "");

// Creates a component as a child of `parent`, like create and createChild in actor/child.cpp.
template <class C, class P> std::shared_ptr<C> makeComponent(const Node* parent, const Name& name, const P& params) {
    if (!name.isValid()) return {};
    if (parent->hasChildNamed(name)) return {};
    NodeArg<Parent> arg(name, sharedFrom<Parent>(parent->weak_from()));
    std::shared_ptr<C> obj(new C(arg, params));
    if (!isAlive(obj)) return {};
    setUp(obj.get());
    if (!isAlive(obj)) return {};
    obj->setParentActive(parent->isActive());
    return obj;
}

// The object manager again, but through an accessor with run counts of its own: here the code does not assume that there was no manager
// to delete (also in 0x003e0d0 and 0x00c9220). The names are guesses.
struct ManagerHolder {                           // what std::unique_ptr<ObjectManager, void (*)(ObjectManager*)> consists of
    ObjectManager* mObject;
    void (*mDestroy)(ObjectManager*);
    void set(ObjectManager* made) {
        ObjectManager* old = mObject;
        mObject = made;
        if (old) mDestroy(old);
    }
    static ManagerHolder& holder() { return reinterpret_cast<ManagerHolder&>(ObjectManager::sInstance); }
    static ObjectManager& manager() {
        if (!holder().mObject) {
            holder().set(new ObjectManager);
            holder().mDestroy = ObjectManager::destroy;
        }
        return *holder().mObject;
    }
};

// 0x00869f0, 0x0043220: not matched, all instructions fit but the order of the rare blocks does not
template <class C, class P> __attribute__((noinline)) std::shared_ptr<C> createComponent(Node* parent, Name name, std::shared_ptr<Object> before, const P& params) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    if (before && !parent->isChild(before)) return {};
    if (!before && parent->mFirstChild) return {};
    std::shared_ptr<C> obj = makeComponent<C>(parent, name, params);
    if (!isAlive(obj)) return {};
    enter(ManagerHolder::manager(), obj);
    if ((parent->mFlags & ObjectFlags::cDead) || (before && (before->mFlags & ObjectFlags::cDead))) destroy(obj.get());
    if (!parent->insertChild(obj.get(), before.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

// The enemies with the parts that the two functions use.
#define ENEMY(NAME, MEMBERS) \
    extern const char s##NAME##Settings[], s##NAME##AttackSettings[]; \
    struct NAME : Node { \
        static const Type& type() { return TypeOf<NAME>::get(); } \
        MEMBERS \
        Reaction react(const HitInfo&, const HitSource&); \
        void onHurt(const HitInfo&, const HitSource&); \
        void onGuarded(const HitInfo&, const HitSource&, int); \
        bool canHit(const HitInfo&); \
        void onHit(const unsigned short&, const HitInfo&, const HitSource&); \
    };
#define BODY(FROM, AT) char _body[AT - FROM]; std::shared_ptr<Body> mBody;
#define DAMAGE(FROM, AT) char _damage[AT - FROM]; DAMAGE_NEXT
#define DAMAGE_NEXT std::shared_ptr<DamageComponent> mDamage; \
    void listenHurt(const HitCallback& call) { mDamage->mHurt->listen(call); } \
    void listenGuarded(const HitCallback& call) { mDamage->mGuarded->listen(call); }
#define ATTACK(FROM, AT) char _attack[AT - FROM]; std::shared_ptr<AttackComponent> mAttack; \
    void listenHit(const std::function<void(unsigned short, const HitInfo&, const HitSource&)>& call) { mAttack->mHit->listen(call); }

ENEMY(DonPawn, BODY(0x88, 0x13e0) DAMAGE(0x13f0, 0x1510))
ENEMY(PukuPuku, BODY(0x88, 0x1008) DAMAGE(0x1018, 0x10d8))
ENEMY(Unnamed, BODY(0x88, 0x1338) DAMAGE(0x1348, 0x13d8))
ENEMY(Kuribo, BODY(0x88, 0x1000) ATTACK(0x1010, 0x1090) DAMAGE_NEXT)
ENEMY(Zombie, BODY(0x88, 0x1000) ATTACK(0x1010, 0x1090) DAMAGE_NEXT)
ENEMY(Teresa, BODY(0x88, 0x1000) ATTACK(0x1010, 0x1100) DAMAGE_NEXT)
ENEMY(GiantBubble, BODY(0x88, 0x1000) ATTACK(0x1010, 0x1030))
ENEMY(Pakkun, BODY(0x88, 0x1010) ATTACK(0x1020, 0x10d0))
ENEMY(DemonPot, BODY(0x88, 0x1000) ATTACK(0x1010, 0x1128))

// What the two functions do differently for each enemy.
template <class T> struct DamageSetUp;
#define DAMAGE_SET_UP(NAME, TITLE, BONE, RADIUS, NOEXCEPT) \
    template <> struct DamageSetUp<NAME> { \
        static const ColliderSettings* settings() { return (const ColliderSettings*)s##NAME##Settings; } \
        static Name title() { return Name(TITLE, sizeof TITLE - 1); } \
        static const char* bone() { return BONE; } \
        static constexpr float cRadius = RADIUS; \
        static constexpr bool cNoexcept = NOEXCEPT;       /* four of the six cannot throw */ \
    };
DAMAGE_SET_UP(DonPawn, "DonPawn:DamageColComp", "n_hara", 1.2f, false)
DAMAGE_SET_UP(Kuribo, "Kuribo::DmgColComp", "head", 0.51f, true)
DAMAGE_SET_UP(PukuPuku, "PukuPuku:DmgColComp", "n_hara", 0.6f, true)
DAMAGE_SET_UP(Unnamed, "DamageColComp", "n_hara", 0.7f, false)
DAMAGE_SET_UP(Zombie, "Zombie:DmgColComp", "spine_b", 0.8f, true)
DAMAGE_SET_UP(Teresa, "Teresa:DmgColComp", "n_hara", 0.55f, true)

template <class T> struct AttackSetUp;
#define ATTACK_SET_UP(NAME, TITLE, BONE, RADIUS, ATTACK) \
    template <> struct AttackSetUp<NAME> { \
        static const AttackSettings* settings() { return (const AttackSettings*)s##NAME##AttackSettings; } \
        static Name title() { return Name(TITLE, sizeof TITLE - 1); } \
        static const char* bone() { return BONE; } \
        static const char* attack() { return ATTACK; } \
        static constexpr float cRadius = RADIUS; \
    };
ATTACK_SET_UP(GiantBubble, "GiantBubble:AtkColComp", "body", 1.4f, "GiantBubble:body_attack")
ATTACK_SET_UP(Kuribo, "Kuribo:AtkColComp", "head", 0.52f, "Kuribo:body_attack")
ATTACK_SET_UP(Pakkun, "Pakkun:AtkColComp", "mouth_root", 0.4f, "Pakkun:body_attack")
ATTACK_SET_UP(DemonPot, "DemonPot:BodyAtkColComp", "spine_a", 0.7f, "DemonPot:body_attack")
ATTACK_SET_UP(Teresa, "Teresa:AttackColComp", "n_hara", 0.55f, "Teresa:body_attack")
ATTACK_SET_UP(Zombie, "Zombie:AtkColComp", "spine_b", 0.7f, "Zombie:body_attack")

template <class T> KEEP void setUpDamage(T* me, const std::weak_ptr<T>& self) noexcept(DamageSetUp<T>::cNoexcept) {
    typedef DamageSetUp<T> SetUp;
    SphereShape sphere(SetUp::cRadius);
    ColliderParams params(sharedFrom<T>(me->weak_from()), SetUp::settings(), me->mBody);
    params.addShape(sphere, SetUp::bone());
    me->mDamage = createComponent<DamageComponent>(me, SetUp::title(), me->mBody, params);
    me->mDamage->setOnHit([self](const HitInfo& info, const HitSource& source) -> Reaction {
        if (std::shared_ptr<T> p = self.lock()) return p->react(info, source);
        return Reaction();
    });
    me->listenHurt([self](const HitInfo& info, const HitSource& source) {
        if (std::shared_ptr<T> p = self.lock()) p->onHurt(info, source);
    });
    me->listenGuarded([self](const HitInfo& info, const HitSource& source) {
        if (std::shared_ptr<T> p = self.lock()) p->onGuarded(info, source, 0);
    });
}

template <class T> KEEP void setUpAttack(T* me, const std::weak_ptr<T>& self) noexcept {
    typedef AttackSetUp<T> SetUp;
    SphereShape sphere(SetUp::cRadius);
    AttackParams params(sharedFrom<T>(me->weak_from()), SetUp::settings(), me->mBody);
    params.addShape(sphere, SetUp::bone());
    me->mAttack = createComponent<AttackComponent>(me, SetUp::title(), me->mBody, params);
    me->mAttack->setName(SetUp::attack());
    me->mAttack->setCanHit([self](const HitInfo& info) {
        std::shared_ptr<T> p = self.lock();
        return isAlive(p) && p->canHit(info);
    });
    me->listenHit([self](unsigned short kind, const HitInfo& info, const HitSource& source) {
        std::shared_ptr<T> p = self.lock();
        if (isAlive(p)) p->onHit(kind, info, source);
    });
}

// Every enemy also enters the list of its kind (see lib/enter.cpp); the second use keeps sharedFrom a function of its own.
template <class T> KEEP void enterList(T* me, ObjectManager& manager) { manager.enterNone(sharedFrom<T>(me->weak_from())); }
#define USE(T) template void enterList(T*, ObjectManager&);
USE(DonPawn) USE(Kuribo) USE(PukuPuku) USE(Unnamed) USE(Zombie) USE(Teresa) USE(GiantBubble) USE(Pakkun) USE(DemonPot)
#define ATTACKS(T) template void setUpAttack(T*, const std::weak_ptr<T>&) noexcept;
ATTACKS(GiantBubble) ATTACKS(Kuribo) ATTACKS(Pakkun) ATTACKS(DemonPot) ATTACKS(Teresa) ATTACKS(Zombie)
template void setUpDamage(DonPawn*, const std::weak_ptr<DonPawn>&);
template void setUpDamage(Kuribo*, const std::weak_ptr<Kuribo>&);
template void setUpDamage(PukuPuku*, const std::weak_ptr<PukuPuku>&);
template void setUpDamage(Unnamed*, const std::weak_ptr<Unnamed>&);
template void setUpDamage(Zombie*, const std::weak_ptr<Zombie>&);
template void setUpDamage(Teresa*, const std::weak_ptr<Teresa>&);
}
// family 0x033d1a0 _ZN3per11setUpDamageINS_7DonPawnEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x0468210 _ZN3per11setUpDamageINS_6KuriboEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x0610980 _ZN3per11setUpDamageINS_8PukuPukuEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x063bbf0 _ZN3per11setUpDamageINS_7UnnamedEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x07a5d50 _ZN3per11setUpDamageINS_6ZombieEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x070c750 _ZN3per11setUpDamageINS_6TeresaEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x0372360 _ZN3per11setUpAttackINS_11GiantBubbleEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x0467cc0 _ZN3per11setUpAttackINS_6KuriboEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x0560260 _ZN3per11setUpAttackINS_6PakkunEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x0600510 _ZN3per11setUpAttackINS_8DemonPotEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x070c200 _ZN3per11setUpAttackINS_6TeresaEEEvPT_RKNSt3__18weak_ptrIS2_EE
// family 0x07a5800 _ZN3per11setUpAttackINS_6ZombieEEEvPT_RKNSt3__18weak_ptrIS2_EE
