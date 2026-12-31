// The mouth of the boss "Dodongo", which eats the bombs. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY dodongo_mouth
#include "actor/BossColliders.h"

namespace per { namespace ENEMY {
struct Entered;                                                     // what the calls get, not known
typedef std::function<void(const Entered&)> EnterCall;
struct Signal { void* _0; Event<void(const Entered&)>* mEvent; char _10[0x48]; void listen(const EnterCall& call) { mEvent->listen(call); } };
struct Signals { char _0[0x570]; Signal mEnter, mLeave; };          // 0x570, 0x5c8
struct Trigger : SolidPart {
    char _90[0x170 - sizeof(SolidPart)];
    std::shared_ptr<Signals> mSignals;                              // 0x170
    std::shared_ptr<Signals> signals() const { return mSignals; }
    Signal& onEnter() { return signals()->mEnter; }
    Signal& onLeave() { return signals()->mLeave; }
};
inline void listenEnter(const std::shared_ptr<Trigger>& part, const EnterCall& call) { part->onEnter().listen(call); }
inline void listenLeave(const std::shared_ptr<Trigger>& part, const EnterCall& call) { part->onLeave().listen(call); }
inline void send(std::shared_ptr<Trigger> part, const LayerSet& layers, unsigned sender) { if (part) part->receive(Message(layers.mBits, sender, nullptr)); }
void insertTriggerInto(NOESCAPE std::shared_ptr<Trigger>* out, Node* parent, NOESCAPE const Name& name, Before* before, const Scene& scene, const Shape& shape, NOESCAPE const bool& on, NOESCAPE const HoldFlags& flags);
MAKER std::shared_ptr<Trigger> insertTrigger(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on, const HoldFlags& flags) {        // 0x032b4e0
    std::shared_ptr<Trigger> made; beforeClip(); insertTriggerInto(&made, parent, name, before.get(), scene, shape, on, flags); return made;
}
__attribute__((used)) inline void otherTrigger(std::shared_ptr<Trigger>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on, const HoldFlags& flags) { *out = insertTrigger(e, name, before, scene, shape, on, flags); }
struct Self : EnemyBase {
    void setUpMouth(const std::weak_ptr<Self>& self) noexcept;
    char _ff0[0x10];
    std::shared_ptr<Model> mModel;                                  // 0x1000
    char _1010[0x38];
    std::shared_ptr<Trigger> mMouth;                                // 0x1048
};
void entered(const std::weak_ptr<Self>& self, const Entered& what); void left(const std::weak_ptr<Self>& self, const Entered& what);
// family 0x031c140 _ZN3per13dodongo_mouth4Self10setUpMouthERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::setUpMouth(const std::weak_ptr<Self>& self) noexcept {
    const Scene& scene = currentScene();
    CapsuleShape capsule(0.85f, 0.125f);
    static const LayerSet cLayers(0x80000002);
    mMouth = insertTrigger(this, NAME("Dodongo:EatBombColComp"), std::shared_ptr<Before>(mModel), scene, capsule, false, HoldFlags(4));
    mMouth->addLayer(0);
    mMouth->setMode(1);
    {
        const Vector3f offset{0, 0, 0.8f};
        std::shared_ptr<BoneJoint> joint = makeJoint(mModel.get(), "jaw", offset, nn::util::Quaternion::ConstantIdentity, Vector3f::ConstantOne);
        mMouth->hold(joint, 0, HoldFlags(1));
    }
    send(mMouth, cLayers, mId);
    listenEnter(mMouth, [self](const Entered& what) { entered(self, what); });
    listenLeave(mMouth, [self](const Entered& what) { left(self, what); });
}
}}
