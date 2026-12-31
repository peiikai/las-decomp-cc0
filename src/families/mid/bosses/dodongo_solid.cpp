// The solid parts of the boss "Dodongo": head and body. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY dodongo_solid
#include "actor/BossColliders.h"

namespace per { namespace ENEMY {
struct Self : EnemyBase {
    void setUpSolids() noexcept;
    char _ff0[0x10];
    std::shared_ptr<Model> mModel;                                  // 0x1000
    char _1010[0x18];
    std::shared_ptr<SolidPart> mHead, mBody;                        // 0x1028, 0x1038
};
// family 0x031ba90 _ZN3per13dodongo_solid4Self11setUpSolidsEv
__attribute__((used)) void Self::setUpSolids() noexcept {
    const Scene& scene = currentScene();
    static const LayerSet cLayers(0x81022088);
    {
        SphereShape sphere(0.6f);
        mHead = insertSolidPart(this, NAME("Dodongo:HeadColComp"), std::shared_ptr<Before>(mModel), scene, sphere, false);
        mHead->addLayer(0);
        mHead->setMode(1);
        mHead->setOffset(Vector3f{0, 0.7f, 0});
        send(mHead, cLayers, mId);
        mHead->setEnabled(true);
    }
    {
        SphereShape sphere(0.75f);
        mBody = insertSolidPart(this, NAME("Dodongo:BodyColComp"), std::shared_ptr<Before>(mModel), scene, sphere, false);
        mBody->addLayer(0);
        mBody->setMode(1);
        {
            std::shared_ptr<BoneJoint> joint = makeJoint(mModel.get(), "body", Vector3f::ConstantZero, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne);
            mBody->hold(joint, 0, HoldFlags{7});
        }
        send(mBody, cLayers, mId);
        mBody->setEnabled(true);
    }
}
}}
