// build: lto
// The four scenes of PhysX, made when they are asked for. Names are ours.
#include "engine/SceneBody.h"

#define USED __attribute__((used))

namespace engine {
class SceneOwner;                       // what scenes are made with
class SimulatedScene {                  // size 0x2e0, 0x10c9d60; the object of engine/SceneBody.h's PhysicsScene
public:
    struct Calls {
        virtual void unknown0();
        virtual void unknown1();
        virtual void unknown2();
        virtual void unknown3();
        virtual void unknown4();
        virtual void unknown5();
        virtual void onEnd();           // +0x30
    };
    void wait() noexcept;               // 0x10cd080: until the step is done
    void end() noexcept { static_cast<Calls*>(&mCalls)->onEnd(); }
    char _0[0x280];
    struct OwnCalls : Calls { void onEnd() override; char _8[0x58]; } mCalls;   // +0x280
};
struct NewScene : std::shared_ptr<SimulatedScene> { NewScene(const SceneOwner& owner, const unsigned& index); };       // 0x10c6950
class PhysicsScenes {
public:
    const std::shared_ptr<SimulatedScene>& getScene(const SceneOwner& owner, unsigned index);
    void endStep();
    char _0[0x38];
    std::array<std::shared_ptr<SimulatedScene>, 4> mScenes;     // +0x38
    bool mIsStepping;                   // +0x78
};
// 0x10c6860 _ZN6engine13PhysicsScenes8getSceneERKNS_10SceneOwnerEj
USED const std::shared_ptr<SimulatedScene>& PhysicsScenes::getScene(const SceneOwner& owner, unsigned index) {
    std::shared_ptr<SimulatedScene>& scene = mScenes[index];
    if (!scene) scene = NewScene(owner, index);
    return mScenes[index];
}
// 0x10c6be0 _ZN6engine13PhysicsScenes7endStepEv
USED void PhysicsScenes::endStep() {
    if (!mIsStepping) return;
    if (mScenes[0]) mScenes[0]->wait();
    if (mScenes[1]) mScenes[1]->wait();
    if (mScenes[2]) mScenes[2]->wait();
    if (mScenes[3]) mScenes[3]->wait();
    if (mScenes[0]) mScenes[0]->end();
    if (mScenes[1]) mScenes[1]->end();
    if (mScenes[2]) mScenes[2]->end();
    if (mScenes[3]) mScenes[3]->end();
    mIsStepping = false;
}
}  // namespace engine
