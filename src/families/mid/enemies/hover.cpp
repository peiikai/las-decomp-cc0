// The enemy "Hover" sets itself up. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY hover
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
    void nameClips();                                               // 0x0423b80, named_clips.cpp
    void makeReaction();                                            // 0x0424160, reactions.cpp
    void enterWait(unsigned char previous); void runWait(); void enterMove(unsigned char previous); void runMove();
    States<13> mMachine;                                      // 0x0ff0
    char mNamedClips[0x20];                                         // 0x1320
    std::shared_ptr<Model> mModel;                                  // 0x1340
    std::shared_ptr<Clips> mClips;                                  // 0x1350
    std::shared_ptr<Walk> mWalk;                                    // 0x1360
    std::shared_ptr<AttackPart> mAttack;                            // 0x1370
    std::shared_ptr<DamagePart> mDamage;                            // 0x1380
    std::shared_ptr<Reactions> mReactions;                          // 0x1390
    std::shared_ptr<Tailor> mTailor;                                // 0x13a0
    std::shared_ptr<HitColor> mHitColor;                            // 0x13b0
    std::shared_ptr<Materials> mMaterials;                          // 0x13c0
};

// family 0x04212e0 _ZN3per5hover4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    std::weak_ptr<Self> self = SELF_POINTER;
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Move", &Self::enterMove, &Self::runMove);
    REACTION_STATES(2)
    const Scene& scene = currentScene();
    WALK("Hover:CharCtrlCom", "Hover", 0.51f, 0.4f, send(mWalk, 0x91f737c8, mId);)
    std::shared_ptr<File> file = mFile;
    MODEL("Hover:SklMdlCom", "Hover")
    nameClips();
    ATTACK("Hover:AttkColCom", "Hover:body_attack", 0.62f, "n_hara", listenHit(mAttack, HIT(hit));)
    DAMAGE("Hover:DmgColCom", 0.65f, "n_hara", )
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    COLORS("Hover:MatAnim", "Hover:DmgColor")
    makeReaction();
    more();
    ready();
}
}
}
