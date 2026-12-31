// The boss "Pakkun" turns four bones of its model itself. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY pakkun_bones
#include "actor/EnemySetUp.h"

namespace per { namespace ENEMY {
struct Bone; struct BoneResult;                                     // what the calls get, not known
typedef std::function<void(Bone&)> BoneCall;
struct BoneEffects {
    void setCall(const char* bone, BoneCall call);                  // 0x104a000
    void set(const char* bone, BoneCall call) { setCall(bone, call); }
};
void makeBoneEffectsInto(NOESCAPE std::shared_ptr<BoneEffects>* out, Node* parent, const Name& name, const std::shared_ptr<Model>& model);
MAKER std::shared_ptr<BoneEffects> makeBoneEffects(Node* parent, const Name& name, const std::shared_ptr<Model>& model) {      // 0x01fe170
    std::shared_ptr<BoneEffects> made; makeBoneEffectsInto(&made, parent, name, model); return made;
}
struct Self : EnemyBase {
    void setUpBones(const std::weak_ptr<Self>& self) noexcept;
    char _ff0[0x20];
    std::shared_ptr<Model> mModel;                                  // 0x1010
    std::shared_ptr<BoneEffects> mBones;                            // 0x1020
};
void turnFirst(const std::weak_ptr<Self>& self, Bone& bone); void turnSecond(const std::weak_ptr<Self>& self, Bone& bone);
// family 0x055ef60 _ZN3per12pakkun_bones4Self10setUpBonesERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::setUpBones(const std::weak_ptr<Self>& self) noexcept {
    mBones = makeBoneEffects(this, NAME("Pakkun:BoneEffectComp"), mModel);
    {   BoneEffects* const& bones = as<BoneEffects*>(mBones);
        auto turn = [self](Bone& bone) { turnFirst(self, bone); };
        bones->set("clavicle1_L", turn);
        bones->set("clavicle1_R", turn);
    }
    {   BoneEffects* const& bones = as<BoneEffects*>(mBones);
        auto turn = [self](Bone& bone) { turnSecond(self, bone); };
        bones->set("clavicle2_L", turn);
        bones->set("clavicle2_R", turn);
    }
}
}}
