// The motions of the boss "Teresa": those of the bones and those of the shapes. Names are guesses; the texts are from the game.
// build: lto
// level: O3
#define ENEMY teresa_clips
#include "actor/EnemySetUp.h"

namespace per { namespace ENEMY {
struct Shapes; struct ShapeTarget; struct ShapeMotion; struct ShapeData;
}}
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::ENEMY::ShapeMotion>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // 0x0022240, kept as a function
}}
namespace per { namespace ENEMY {
struct Shapes : Node {
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8(); virtual void ve0(); virtual void ve8();
    virtual ShapeTarget* target();                                  // 0xf0
};
struct ShapeSource { std::shared_ptr<ShapeData> mObject; void* mMore; };
void makeShapesInto(NOESCAPE std::shared_ptr<Shapes>* out, Node* parent, const Name& name, const std::shared_ptr<Model>& model);
MAKER std::shared_ptr<Shapes> makeShapes(Node* parent, const Name& name, const std::shared_ptr<Model>& model) {                 // 0x07119e0
    std::shared_ptr<Shapes> made; makeShapesInto(&made, parent, name, model); return made;
}
void findShapesInto(NOESCAPE ShapeSource* out, const Archive* archive, const char* name);
MAKER ShapeSource findShapes(const Archive* archive, const char* name) { ShapeSource made; findShapesInto(&made, archive, name); return made; }                       // 0x1046b30
void makeShapeMotionInto(NOESCAPE std::shared_ptr<ShapeMotion>* out, ShapeData* data, void* more, ShapeTarget* target);
MAKER std::shared_ptr<ShapeMotion> makeShapeMotion(ShapeSource source, ShapeTarget* target) {                                  // 0x102e530
    std::shared_ptr<ShapeMotion> made; beforeClip(); makeShapeMotionInto(&made, source.mObject.get(), source.mMore, target); return made;
}
struct Self : EnemyBase {
    void setUpClips() noexcept;
    char _ff0[0x10];
    std::shared_ptr<Model> mModel;                                  // 0x1000
    std::shared_ptr<Clips> mClips;                                  // 0x1010
    std::shared_ptr<Motion> mMotions[5];                            // 0x1020
    std::shared_ptr<Shapes> mShapes;                                // 0x1070
    std::shared_ptr<ShapeMotion> mShapeMotions[5];                  // 0x1080
};
// family 0x070b4c0 _ZN3per12teresa_clips4Self10setUpClipsEv
__attribute__((used)) void Self::setUpClips() noexcept {
    mClips = makeClips(this, NAME("Teresa:SklAnimComp"), mModel);
    static const char* const names[] = {"pop", "run", "teleport", "wait", "walk"};
    Bones* bones = as<std::shared_ptr<Animation>>(mClips)->bones();
    for (size_t i = 0; i < 5; i++) mMotions[i] = makeMotion(findMotion(mFile.get(), names[i]), bones);
    mShapes = makeShapes(this, NAME("Teresa:ShapeAnimComp"), mModel);
    ShapeTarget* target = mShapes->target();
    for (size_t i = 0; i < 5; i++) mShapeMotions[i] = makeShapeMotion(findShapes(mFile.get(), names[i]), target);
}
}}
