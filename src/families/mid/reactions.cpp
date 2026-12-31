// The component that decides how an enemy reacts to a hit: every enemy makes one and fills in which of its states stands for which reaction.
// Names are guesses, except the texts and the names of the states, which are from the game.
// build: lto
#include "actor/SkeletonClips.h"
#include <stdexcept>
#include <string.h>

namespace per {
struct Setup;                                                       // the constant values, not known
struct HitInfo;
struct ShortText {                                                  // up to 31 characters, stored in place
    char mText[0x20] = {};
    size_t mLength = 0;                                             // 0x20
    ShortText(const Name& name) {
        if (name.size() >= sizeof(mText)) throw std::length_error("Length error.");
        mLength = name.size();
        if (mLength) memcpy(mText, name.data(), mLength);
        mText[mLength] = '\0';
    }
};
struct EventName { ShortText mName; bool mFlag = false; EventName(const Name& name) : mName(name) {} };
struct Expected;                                                    // an event that somebody wants to be told about
void expect(Expected& e, const EventName& event, const std::weak_ptr<Actor>& owner);                       // lib/named.cpp, a copy for each enemy
struct HitTint; struct ThrowPart;

// The states behind the reactions, in the order in which most enemies fill them in.
enum Kind { Brace = 3, Burn = 8, Damage = 6, Dead = 11, Defense = 7, Disappear = 2, Fall = 9, Hazy = 4, Stun = 5, Suspend = 1, Vacuum = 10 };
template <int N, int cSize> struct alignas(16) MadePart : PartOf<N> {
    MadePart(const NodeArg<ParentOf<N>>& arg, const Setup& setup);
    virtual ~MadePart();
    char _88[cSize - 0x88];
};
typedef MadePart<91, 0x310> ReactionPart;                               // the number keeps the run counts apart
template <class T> void makePartInto(NOESCAPE std::shared_ptr<T>* out, Node* parent, const Name& name, const Setup& setup);     // 0x0169080, parts_made.cpp
template <class T> MAKER std::shared_ptr<T> makePart(Node* parent, const Name& name, const Setup& setup) { std::shared_ptr<T> made; makePartInto(&made, parent, name, setup); return made; }
typedef std::function<void(const HitInfo&)> ReactionCall;
struct Reactions {                                                  // what is in the part
    char _0[0x58];
    std::shared_ptr<HitTint> mColor;                                // 0x58
    char _68[0x80 - 0x68];
    ReactionCall mCall;                                             // 0x80
    char _b0[0xca - 0xb0];
    unsigned short mWithout;                                        // 0xca: a bit for each reaction that the enemy does not have
    char _cc[2];
    unsigned char mStates[0x10];                                    // 0xce
    char _de[0x171 - 0xde];
    bool m_171;
    char _172[0x294 - 0x172];
    float m_294;
    void on(Kind kind, int state) { mStates[kind] = state; mWithout &= ~(1 << kind); }
    void allow(Kind kind) { mWithout &= ~(1 << kind); }
    void off(Kind kind) { mWithout |= 1 << kind; }
    void allOff() { mWithout = 0xffff; }
    void set171(bool on) { m_171 = on; }
    void set294(float value) { m_294 = value; }
    void setCall(ReactionCall call) { mCall = call; }
    void setColor(const std::shared_ptr<HitTint>& color) { mColor = color; }
};
void setThrownAttack(void* state, ThrowPart* attack);
struct ThrownState { __attribute__((noinline)) void setAttack(std::shared_ptr<ThrowPart> attack) { beforeClip(); setThrownAttack(this, attack.get()); } };       // 0x07d5670, shortened
__attribute__((used)) inline void otherThrow(ThrownState* state, const std::shared_ptr<ThrowPart>& attack) { state->setAttack(attack); }
void loadEnemy(Node* enemy, const Name& name, const std::shared_ptr<Model>& model);                                      // enemy_load.cpp, a copy for each enemy
template <class E> struct Acts { static void react(const std::weak_ptr<E>& self, const HitInfo& info); static void react(E* self, const HitInfo& info); };

#define ENEMY(E, AT) struct E : Node { \
    char _88[AT - 0x88]; \
    std::shared_ptr<ReactionPart> mReaction; \
    Reactions* reaction() { return (Reactions*)mReaction.get(); } \
    template <class T> T& at(int offset) { return *(T*)((char*)this + offset); } \
    void makeReaction() noexcept; \
    void makeReactionFor(const std::weak_ptr<E>& self) noexcept; \
    void makeReactionLoud(); \
    void makeReactionLoudFor(const std::weak_ptr<E>& self); \
}
#define MAKE(TEXT, SETUP) mReaction = makePart<ReactionPart>(this, NAME(TEXT), *(const Setup*)&SETUP)
#define ON(KIND, STATE) reaction()->on(KIND, STATE);
#define OFF(KIND) reaction()->off(KIND);
#define ALL_ON(FIRST) ON(Brace, FIRST) ON(Burn, FIRST + 1) ON(Damage, FIRST + 2) ON(Dead, FIRST + 3) ON(Defense, FIRST + 4) ON(Disappear, FIRST + 5) \
    ON(Fall, FIRST + 6) ON(Hazy, FIRST + 7) ON(Stun, FIRST + 8) ON(Suspend, FIRST + 9) ON(Vacuum, FIRST + 10)
#define CALL_SELF(E) reaction()->setCall([self](const HitInfo& info) { Acts<E>::react(self, info); });
#define CALL_THIS(E) reaction()->setCall([this](const HitInfo& info) { Acts<E>::react(this, info); });
#define COLOR(AT) reaction()->setColor(at<std::shared_ptr<HitTint>>(AT));
#define LOAD(TEXT, AT) loadEnemy(this, NAME(TEXT), at<std::shared_ptr<Model>>(AT));
#define THROWS(AT) at<ThrownState>(0xbd0).setAttack(at<std::shared_ptr<ThrowPart>>(AT));
extern const char ro_16f3924, ro_16eeb04, ro_16eef68, ro_16efa74, ro_16f0d30, ro_16f137c, ro_16f17d8, ro_16f1d58, ro_16f2470, ro_16f2af8, ro_16f2e08, ro_16f3830, ro_16f4664, ro_16f51e8, ro_16f56a4, ro_16f7048, ro_16f7128, ro_16f7208, ro_16f74ac, ro_16f7ac0, ro_16f8bdc;

#define EXPECT(TEXT, AT, OWNER) { EventName event(NAME(TEXT)); expect(at<Expected>(AT), event, at<std::weak_ptr<Actor>>(OWNER)); }
ENEMY(GiantBubble, 0x1138);
// family 0x0372fd0 _ZN3per11GiantBubble15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void GiantBubble::makeReactionFor(const std::weak_ptr<GiantBubble>& self) noexcept {
    MAKE("GiantBubble:ReactionComp", ro_16f137c);
    reaction()->set171(false);
    reaction()->allOff();
    CALL_SELF(GiantBubble)
}
ENEMY(Pokey, 0x1260);
// family 0x05c5890 _ZN3per5Pokey19makeReactionLoudForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void Pokey::makeReactionLoudFor(const std::weak_ptr<Pokey>& self) {
    MAKE("Pokey:EnemyReactionCom", ro_16f51e8);
    reaction()->set171(false);
    ON(Suspend, 8)
    OFF(Brace) OFF(Hazy) OFF(Stun) OFF(Damage) OFF(Defense) OFF(Burn) OFF(Fall) OFF(Vacuum) OFF(Dead)
    CALL_SELF(Pokey)
}
ENEMY(HiploopHover, 0x14d0);
// family 0x03e8d60 _ZN3per12HiploopHover16makeReactionLoudEv
__attribute__((used)) void HiploopHover::makeReactionLoud() {
    MAKE("HiploopHover:EnemyReactionCom", ro_16f1d58);
    ON(Suspend, 12)
    OFF(Brace) OFF(Defense) OFF(Damage) OFF(Hazy) OFF(Stun) OFF(Burn) OFF(Fall) OFF(Vacuum) OFF(Dead)
    reaction()->set171(false);
    CALL_THIS(HiploopHover)
    COLOR(0x1500)
    LOAD("HiploopHover", 0x1460)
}
ENEMY(Hover, 0x1390);
// family 0x0424160 _ZN3per5Hover16makeReactionLoudEv
__attribute__((used)) void Hover::makeReactionLoud() {
    MAKE("Hover:EnemyReactionCom", ro_16f2470);
    reaction()->set171(false);
    ALL_ON(2)
    CALL_THIS(Hover)
    COLOR(0x13b0)
    LOAD("Hover", 0x1350)
}
ENEMY(PawnEnemy, 0x1390);
// family 0x056b430 _ZN3per9PawnEnemy16makeReactionLoudEv
__attribute__((used)) void PawnEnemy::makeReactionLoud() {
    MAKE("Pawn:EnemyReactionCom", ro_16f4664);
    reaction()->set171(false);
    reaction()->set294(3);
    ALL_ON(2)
    CALL_THIS(PawnEnemy)
    COLOR(0x13b0)
    LOAD("Pawn", 0x1350)
    THROWS(0x13d0)
    at<unsigned char>(0xed6) = 1;
}
ENEMY(MimicEnemy, 0x13b0);
// family 0x0501240 _ZN3per10MimicEnemy19makeReactionLoudForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void MimicEnemy::makeReactionLoudFor(const std::weak_ptr<MimicEnemy>& self) {
    MAKE("Mimic:EnemyReactionCom", ro_16f3830);
    reaction()->set171(false);
    ALL_ON(2)
    CALL_SELF(MimicEnemy)
    COLOR(0x13d0)
    LOAD("Mimic", 0x1370)
    THROWS(0x13f0)
    at<unsigned char>(0xed6) = 5;
}
ENEMY(TeresaEnemy, 0x14e0);
// family 0x070d170 _ZN3per11TeresaEnemy15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void TeresaEnemy::makeReactionFor(const std::weak_ptr<TeresaEnemy>& self) noexcept {
    MAKE("Teresa:ReactionComp", ro_16f74ac);
    std::shared_ptr<ReactionPart>& part = at<std::shared_ptr<ReactionPart>>(0x14e0);              // through a reference of another form: the address stays in a register
    auto reaction = [&part]() { return (Reactions*)part.get(); };
    reaction()->set171(false);
    reaction()->set294(3);
    ALL_ON(4)
    OFF(Hazy) OFF(Stun) OFF(Defense) OFF(Burn) OFF(Fall) OFF(Vacuum)
    CALL_SELF(TeresaEnemy)
    COLOR(0x10e0)
    LOAD("Teresa", 0x1010)
}
ENEMY(PukuPukuEnemy, 0x15a0);
// family 0x06117d0 _ZN3per13PukuPukuEnemy15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void PukuPukuEnemy::makeReactionFor(const std::weak_ptr<PukuPukuEnemy>& self) noexcept {
    MAKE("PukuPuku:ReactionComp", ro_16f56a4);
    reaction()->set171(false);
    ALL_ON(8)
    OFF(Stun) OFF(Defense) OFF(Fall) OFF(Vacuum)
    CALL_SELF(PukuPukuEnemy)
    COLOR(0x10b8)
    LOAD("PukuPuku", 0x1018)
}
ENEMY(ZombieEnemy, 0x1500);
// family 0x07a6e90 _ZN3per11ZombieEnemy15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void ZombieEnemy::makeReactionFor(const std::weak_ptr<ZombieEnemy>& self) noexcept {
    MAKE("Zombie:ReactionComp", ro_16f8bdc);
    reaction()->set171(false);
    ALL_ON(4)
    OFF(Suspend) OFF(Stun) OFF(Defense)
    CALL_SELF(ZombieEnemy)
    COLOR(0x1080)
    LOAD("Zombie", 0x1010)
}
ENEMY(KuriboEnemy, 0x1460);
// family 0x0468d00 _ZN3per11KuriboEnemy15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void KuriboEnemy::makeReactionFor(const std::weak_ptr<KuriboEnemy>& self) noexcept {
    MAKE("Kuribo:ReactionComp", ro_16f2af8);
    ALL_ON(4)
    OFF(Stun) OFF(Defense)
    CALL_SELF(KuriboEnemy)
    COLOR(0x1080)
    LOAD("Kuribo", 0x1020)
    if (at<bool>(0x14c4)) {
        at<unsigned char>(0x3e2) = 2;
        at<unsigned char>(0x532) = 2;
        at<unsigned char>(0x822) = 2;
        OFF(Suspend)
    }
}
ENEMY(Albatoss, 0x14c8);
// family 0x01676e0 _ZN3per8Albatoss15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void Albatoss::makeReactionFor(const std::weak_ptr<Albatoss>& self) noexcept {
    MAKE("Albatoss:ReactionComp", ro_16eeb04);
    reaction()->set171(false);
    reaction()->allOff();
    CALL_SELF(Albatoss)
    COLOR(0x1150)
    EXPECT("AlbatossEnd", 0x14e8, 0x14d8)
}
ENEMY(Angler, 0x1550);
// family 0x01934e0 _ZN3per6Angler15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void Angler::makeReactionFor(const std::weak_ptr<Angler>& self) noexcept {
    MAKE("Angler:ReactionComp", ro_16eef68);
    reaction()->set171(false);
    reaction()->allOff();
    CALL_SELF(Angler)
    COLOR(0x10f0)
    EXPECT("AnglerEnd", 0x1570, 0x1560)
}
ENEMY(Dodongo, 0x14d8);
// family 0x031e2a0 _ZN3per7Dodongo15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void Dodongo::makeReactionFor(const std::weak_ptr<Dodongo>& self) noexcept {
    MAKE("Dodongo:ReactionComp", ro_16f0d30);
    reaction()->set171(false);
    ON(Suspend, 10)
    reaction()->allOff();
    reaction()->allow(Suspend);
    CALL_SELF(Dodongo)
    EXPECT("DodongoEnd", 0x1740, 0x1730)
}
ENEMY(HeihoEnemy, 0x1390);
// family 0x03a3d00 _ZN3per10HeihoEnemy19makeReactionLoudForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void HeihoEnemy::makeReactionLoudFor(const std::weak_ptr<HeihoEnemy>& self) {
    MAKE("Heiho:EnemyReactionCom", ro_16f17d8);
    reaction()->set171(false);
    ALL_ON(2)
    CALL_SELF(HeihoEnemy)
    COLOR(0x13b0)
    LOAD("Heiho", 0x1350)
    THROWS(0x13d0)
    at<unsigned char>(0xed6) = 4;
}
ENEMY(StretchyGhost, 0x1550);
// family 0x06e88d0 _ZN3per13StretchyGhost12makeReactionEv
__attribute__((used)) void StretchyGhost::makeReaction() noexcept {
    MAKE("EnemyReactionComponent", (at<unsigned short>(0xa0) == 0x4c ? ro_16f7048 : at<unsigned short>(0xa0) == 0x4b ? ro_16f7208 : ro_16f7128));
    ALL_ON(7)
    CALL_THIS(StretchyGhost)
    COLOR(0x1570)
    LOAD("StretchyGhost", 0x14f0)
}
ENEMY(Lanmola, 0x1480);
// family 0x0482a60 _ZN3per7Lanmola16makeReactionLoudEv
__attribute__((used)) void Lanmola::makeReactionLoud() {
    MAKE("EnemyReaction", ro_16f2e08);
    ALL_ON(4)
    EXPECT("LanmolaEnd", 0x1490, 0x14e0)
    CALL_THIS(Lanmola)
    COLOR(0x1460)
    LOAD("Lanmola", 0x1420)
    OFF(Suspend)
}
ENEMY(TurtleRock, 0x1380);
// family 0x0738810 _ZN3per10TurtleRock19makeReactionLoudForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void TurtleRock::makeReactionLoudFor(const std::weak_ptr<TurtleRock>& self) {
    MAKE("EnemyReactionComponent", ro_16f7ac0);
    ON(Damage, 11)
    ON(Dead, 12)
    EXPECT("TurtleRockEnd", 0x1390, 0x1a38)
    CALL_SELF(TurtleRock)
    COLOR(0x1a08)
}
ENEMY(Boss, 0x1880);
// family 0x02173f0 _ZN3per4Boss16makeReactionLoudEv
__attribute__((used)) void Boss::makeReactionLoud() {
    MAKE("EnemyReactionComponent", ro_16efa74);
    ALL_ON(17)
    CALL_THIS(Boss)
    COLOR(0x1860)
    ON(Dead, 16)
    OFF(Brace) OFF(Hazy) OFF(Stun) OFF(Defense) OFF(Damage) OFF(Burn) OFF(Fall) OFF(Vacuum)
}
struct TimedState { void clearCall() noexcept; };                    // 0x050cba0
ENEMY(MiniglerEnemy, 0x14b0);
// family 0x050b8a0 _ZN3per13MiniglerEnemy15makeReactionForERKNSt3__18weak_ptrIS0_EE
__attribute__((used)) void MiniglerEnemy::makeReactionFor(const std::weak_ptr<MiniglerEnemy>& self) noexcept {
    MAKE("Minigler:ReactionComp", ro_16f3924);
    std::shared_ptr<ReactionPart>& part = at<std::shared_ptr<ReactionPart>>(0x14b0);
    auto reaction = [&part]() { return (Reactions*)part.get(); };
    reaction()->set171(false);
    ALL_ON(5)
    OFF(Brace) OFF(Hazy) OFF(Stun) OFF(Defense) OFF(Burn) OFF(Fall) OFF(Vacuum)
    CALL_SELF(MiniglerEnemy)
    COLOR(0x1050)
    LOAD("Minigler", 0x1010)
    at<TimedState>(0x560).clearCall();
    at<TimedState>(0x840).clearCall();
    at<TimedState>(0xfb0).clearCall();
}
}
