// The model of the boss "Hiploop" and the place at its nose. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY hiploop_model
#include "actor/EnemySetUp.h"

namespace per { namespace ENEMY {
struct Self : EnemyBase {
    void setUpModel() noexcept;
    char _ff0[0x10];
    std::shared_ptr<Model> mModel;                                  // 0x1000
    char _1010[0x14d0 - 0x1010];
    std::shared_ptr<Joint> mNose;                                   // 0x14d0
};
// family 0x03d50a0 _ZN3per13hiploop_model4Self10setUpModelEv
__attribute__((used)) void Self::setUpModel() noexcept {
    ModelSource source = findModel(mFile.get(), "Hiploop");
    mModel = insertModel(this, NAME("Hiploop:SklMdlComp"), std::shared_ptr<Before>(firstChild()), source, Manager::instance().mWorld);
    const nn::util::Quaternion rotation = rotationFrom(0, 1.5707964f, 0);
    mNose = makeJoint(mModel.get(), "nose", Vector3f::ConstantZero, rotation, Vector3f::ConstantOne);
}
}}
