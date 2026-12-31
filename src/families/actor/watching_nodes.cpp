// Creates a node that keeps a weak pointer to some object, together with one plain value. Names are guesses.
// build: lto
#include <vector>
#include "actor/Factory.h"
#include "actor/std.h"

namespace per {
struct Scene : Node { static const Type& type() { return TypeOf<Scene>::get(); } };
struct Child;
struct Noticed;
struct Task { virtual ~Task(); };

struct SceneObject : std::enable_shared_from_this<SceneObject> {                         // type 0x1cab328
    SceneObject(const NodeArg<Scene>&);                                                  // 0x0fab9d0
    virtual int priority();                                                               // 0x003dfb0
    virtual ~SceneObject();
    char _18[0x30];
};
struct SceneNode : SceneObject {
    SceneNode(const NodeArg<Scene>& arg) : SceneObject(arg), mParent(std::shared_ptr<Scene>(arg.parent)) {}
    ~SceneNode();
    std::weak_ptr<Scene> mParent;                                                        // 0x48
};
struct Ticket {                                                                           // vtable 0x1c35300
    virtual ~Ticket();
    void* _8 = nullptr;
    std::shared_ptr<void> mHolder;                                                        // 0x10
    bool _20 = false, _21 = false, _22 = false;
    float _24 = 0, _28 = 0;
};
struct WatchingNode : SceneNode {                                                         // type 0x1cab378, vtable 0x1c49850
    WatchingNode(const NodeArg<Scene>& arg, std::shared_ptr<Noticed> watched) : SceneNode(arg), mWatched(watched) {}
    ~WatchingNode();
    Ticket mTicket;                                                                       // 0x58
    bool _88 = false;
    int mCapacity = 0x400;                                                                // 0x8c
    std::weak_ptr<Noticed> mWatched;                                                      // 0x90
};
// Both functions make the same class (one type, one vtable). It is a template here because the game has the constructor inline in both.
template <class V> struct ValueNode : WatchingNode {                                      // type 0x1cab3d8, vtable 0x1c499f0
    ValueNode(const NodeArg<Scene>& arg, std::shared_ptr<Noticed> watched, int value) : WatchingNode(arg, watched), mValue(value) {}
    ~ValueNode();                                                                         // 0x10545d0
    std::vector<std::unique_ptr<Task>> mTasks;                                            // 0xa0
    int mValue;                                                                           // 0xb8
};
template <class V> __attribute__((noinline)) std::shared_ptr<ValueNode<V>> makeValueNode(const NodeArg<Scene>& arg, const std::shared_ptr<Noticed>& watched, const V& value) {
    return std::shared_ptr<ValueNode<V>>(new ValueNode<V>(arg, watched, value));
}
// Some caller; twice, so that the function is not inlined.
template <class V> __attribute__((used)) void useValueNode(const NodeArg<Scene>& arg, const std::shared_ptr<Noticed>& watched, const V& value) {
    makeValueNode(arg, watched, value); makeValueNode(arg, watched, value);
}
template void useValueNode(const NodeArg<Scene>&, const std::shared_ptr<Noticed>&, const int&);
template void useValueNode(const NodeArg<Scene>&, const std::shared_ptr<Noticed>&, const unsigned char&);
}
// family 0x01c2f40 _ZN3per13makeValueNodeIiEENSt3__110shared_ptrINS_9ValueNodeIT_EEEERK7NodeArgINS_5SceneEERKNS2_INS_7NoticedEEERKS4_
// family 0x0460df0 _ZN3per13makeValueNodeIhEENSt3__110shared_ptrINS_9ValueNodeIT_EEEERK7NodeArgINS_5SceneEERKNS2_INS_7NoticedEEERKS4_
