// The enemy "PolsVoice" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY polsvoice
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
// A part that answers to the song of the ocarina within a distance (families/mid/watches.cpp has the maker, 0x5d4760).
struct Song;                                                        // what the callback gets, not known
typedef std::function<void(const Song&)> SongCall;                  // the counts say that it is another type than the others
struct OcarinaPart {
    char _0[0x158];
    Event<void(const Song&)>* mHeard;                               // 0x158
};
void insertOcarinaInto(NOESCAPE std::shared_ptr<OcarinaPart>* out, Node* parent, NOESCAPE const Name& name, Before* before, NOESCAPE const float& distance);
MAKER std::shared_ptr<OcarinaPart> insertOcarina(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const float& distance) {
    std::shared_ptr<OcarinaPart> made; beforeClip(); insertOcarinaInto(&made, parent, name, before.get(), distance); return made;
}
inline std::shared_ptr<OcarinaPart> prependOcarina(Node* parent, const float& distance, const Name& name) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    return insertOcarina(parent, name, std::shared_ptr<Before>(*(const std::shared_ptr<Before>*)&parent->mFirstChild), distance);
}
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void enterStart(unsigned char previous); void runStart(); void enterBegin(unsigned char previous); void runBegin();
    void enterLoop(unsigned char previous); void runLoop(); void leaveLoop(unsigned char next); void enterFall(unsigned char previous); void runFall();
    void enterEnd(unsigned char previous); void runEnd(); void enterDead(unsigned char previous); void runDead(); void leaveDead(unsigned char next);
    States<17> mMachine;                                            // 0x0ff0
    char _1400[0x1468 - 0x1400];
    std::shared_ptr<Model> mModel;                                  // 0x1468
    std::shared_ptr<Clips> mClips;                                  // 0x1478
    std::shared_ptr<Walk> mWalk;                                    // 0x1488
    std::shared_ptr<AttackPart> mAttack;                            // 0x1498
    std::shared_ptr<DamagePart> mDamage;                            // 0x14a8
    std::shared_ptr<Reactions> mReactions;                          // 0x14b8
    std::shared_ptr<OcarinaPart> mOcarina;                          // 0x14c8
    std::shared_ptr<Tailor> mTailor;                                // 0x14d8
    std::shared_ptr<Materials> mMaterials;                          // 0x14e8
    std::shared_ptr<HitColor> mHitColor;                            // 0x14f8
    std::shared_ptr<AttackPart> mThrowAttack;                       // 0x1508
    std::shared_ptr<Motion> mMotions[5];                            // 0x1518
};
static_assert(__builtin_offsetof(Self, mModel) == 0x1468, "");
extern const char* const cMotions[5];                               // 0x1b9f748: "dead_oc" and others
void heard(const std::weak_ptr<Self>& self, const Song& song);
inline void listenHeard(const std::shared_ptr<OcarinaPart>& part, const SongCall& call) { part->mHeard->listen(call); }

// family 0x05cfa00 _ZN3per9polsvoice4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    const Scene& scene = currentScene();
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = SELF_POINTER;
    WALK("CharaControlCom", "PolsVoice", 0.64f, 0.75f, mWalk->setE0(0.49999997f); send(mWalk, 0x91f737c8, mId);)
    {
        MODEL("SkeletalModelCom", "PolsVoice")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    ATTACK("AttackColComp", "PolsVoice:body_attack", 0.6f, "n_hara", listenHit(mAttack, HIT(hit));)
    THROW_ATTACK("PolsVoice:ThrowAttkColCom", "PolsVoice:throw_attack", 0.7f, 0.6f, "n_hara")
    DAMAGE("DamageColComp", 0.7f, "n_hara", )
    for (size_t i = 0; i < 5; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mHitColor = makeHitColor(this, NAME("DamageColor"), mMaterials);
    mMachine.setOwner(this);
    mMachine.set(0, "JumpStart", &Self::enterStart, &Self::runStart);
    mMachine.set(1, "JumpBegin", &Self::enterBegin, &Self::runBegin);
    mMachine.set(2, "JumpLoop", &Self::enterLoop, &Self::runLoop);
    mMachine.set(3, "JumpFall", &Self::enterFall, &Self::runFall);
    mMachine.set(4, "JumpEnd", &Self::enterEnd, &Self::runEnd);
    mMachine.set(5, "OcarinaDead", &Self::enterDead, &Self::runDead);
    REACTION_STATES(6)
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    WATER_SURFACE
    ((ColorCalls*)mHitColor.get())->setTailor(mTailor);
    mReactions = makeReactions(this, NAME("EnemyReactionComponent"), cReactions);
    mReactions->m_171 = false;
    ALL_ON(6)
    CALL_SELF
    mReactions->setColor(mHitColor);
    loadEnemy(this, NAME("PolsVoice"), mClips);
    THROWN_BY(mThrowAttack)
    at<unsigned char>(this, 0xed6) = 4;
    mOcarina = prependOcarina(this, 20.0f, NAME("OcarinaReaction"));
    listenHeard(mOcarina, [self](const Song& song) { heard(self, song); });
    more();
    ready();
}
}
}
