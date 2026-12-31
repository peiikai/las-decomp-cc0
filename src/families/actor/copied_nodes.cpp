// Creates a node that keeps the pointer it is given, once more as its concrete class from the first level on. Names are guesses.
// build: lto
#include "actor/Factory.h"
#include "actor/std.h"

namespace per {
struct Scene : Node { static const Type& type() { return TypeOf<Scene>::get(); } };
struct Kept; struct Last;
struct GivenObject : Object {};                                                                // what is given
struct Special : GivenObject {};                                                               // type 0x1cab3d8
std::shared_ptr<Special> castSource(const std::shared_ptr<GivenObject>& p) {
    GivenObject* o = p.get();
    const Type& type = TypeOf<Special>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<Special>(p, static_cast<Special*>(o));
    return {};
}
struct SceneObject : std::enable_shared_from_this<SceneObject> {                          // type 0x1cab328
    SceneObject(const NodeArg<Scene>&);                                                  // 0x0fab9d0
    virtual int priority();                                                               // 0x003dfb0
    virtual void v08();
    virtual ~SceneObject() {}
    char _18[0x28];
    int mFlags;                                                                           // 0x40
};
struct SceneNode : SceneObject {
    SceneNode(const NodeArg<Scene>& arg) : SceneObject(arg), mParent(std::shared_ptr<Scene>(arg.parent)) {}
    int priority() override;
    ~SceneNode() { ObjectManager& m = ObjectManager::instance(); if (mFlags & 8) --m.mEntered; }
    std::weak_ptr<Scene> mParent;                                                        // 0x48
};
struct SourceNode : SceneNode {                                                           // vtable 0x1b5bb50
    SourceNode(const NodeArg<Scene>& arg, std::shared_ptr<GivenObject> source, int level, unsigned char on) : SceneNode(arg), mSource(source), mLevel(level), mOn(on) {
        if (level >= 1) mSpecial = castSource(mSource);
    }
    std::shared_ptr<Kept> _58, _68;
    std::shared_ptr<GivenObject> mSource;                                                     // 0x78
    std::shared_ptr<Special> mSpecial;                                                   // 0x88
    std::shared_ptr<Kept> _98, _a8, _b8;
    int mLevel;                                                                           // 0xc8
    unsigned char mOn;                                                                             // 0xcc
    std::shared_ptr<Last> _d0;
};
template <class L> __attribute__((noinline)) std::shared_ptr<SourceNode> makeSourceNode(const NodeArg<Scene>& arg, const std::shared_ptr<GivenObject>& source, const L& level) {
    return std::shared_ptr<SourceNode>(new SourceNode(arg, source, level, false));
}
template <class L> __attribute__((noinline)) std::shared_ptr<SourceNode> makeSourceNode(const NodeArg<Scene>& arg, const std::shared_ptr<GivenObject>& source, const L& level, const unsigned char& on) {
    return std::shared_ptr<SourceNode>(new SourceNode(arg, source, level, on));
}
__attribute__((noinline)) std::shared_ptr<SourceNode> makeSpecialNode(const NodeArg<Scene>& arg, const std::shared_ptr<GivenObject>& source) {
    return std::shared_ptr<SourceNode>(new SourceNode(arg, source, 1, false));
}
// Some callers; each function twice, so that it is not inlined.
template <class L> __attribute__((used)) void useSourceNode(const NodeArg<Scene>& arg, const std::shared_ptr<GivenObject>& source, const L& level, const unsigned char& on) {
    makeSourceNode(arg, source, level); makeSourceNode(arg, source, level);
    makeSourceNode(arg, source, level, on); makeSourceNode(arg, source, level, on);
    makeSpecialNode(arg, source); makeSpecialNode(arg, source);
}
template void useSourceNode(const NodeArg<Scene>&, const std::shared_ptr<GivenObject>&, const unsigned char&, const unsigned char&);
template void useSourceNode(const NodeArg<Scene>&, const std::shared_ptr<GivenObject>&, const int&, const unsigned char&);
}
// family 0x0460850 _ZN3per14makeSourceNodeIhEENSt3__110shared_ptrINS_10SourceNodeEEERK7NodeArgINS_5SceneEERKNS2_INS_11GivenObjectEEERKT_
// family 0x01c29a0 _ZN3per14makeSourceNodeIiEENSt3__110shared_ptrINS_10SourceNodeEEERK7NodeArgINS_5SceneEERKNS2_INS_11GivenObjectEEERKT_
// family 0x0d4ddd0 _ZN3per14makeSourceNodeIhEENSt3__110shared_ptrINS_10SourceNodeEEERK7NodeArgINS_5SceneEERKNS2_INS_11GivenObjectEEERKT_RKh
// family 0x06ec150 _ZN3per15makeSpecialNodeERK7NodeArgINS_5SceneEERKNSt3__110shared_ptrINS_11GivenObjectEEE
// The constructor itself (0x00e5f60) is not matched: only the clean-up is left, where the game has ~SceneNode inline and we get a call.
