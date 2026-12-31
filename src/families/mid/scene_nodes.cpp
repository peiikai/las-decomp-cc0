// Creating a node with a shared object and hanging it below its parent. Names are guesses.
// build: lto
#include "actor/Part.h"
#include "actor/SceneNode.h"
#include "nn/Vector3f.h"
#include <functional>
namespace nn { namespace util { struct Quaternion { long a, b; __attribute__((visibility("default"))) static const Quaternion ConstantIdentity; }; } }

namespace per {
template <int N> struct ThingOf;                          // the shared object that a node holds; the number tells the counts apart
template <int N> struct NodeA : SceneNodeOf<N> {                                          // vtable 0x1b5bb50, 0xe0 bytes
    NodeA(const NodeArg<ParentOf<N>>& arg, std::shared_ptr<ThingOf<N>> thing) : SceneNodeOf<N>(arg), mThing(thing) { __builtin_memset(_88, 0, sizeof _88); }
    ~NodeA();
    std::weak_ptr<ThingOf<N>> m_58, m_68;
    std::shared_ptr<ThingOf<N>> mThing;                                                        // 0x78
    char _88[0x45];
    std::shared_ptr<ThingOf<N>> m_d0;
};
template <int N> struct NodeB : SceneNodeOf<N> {                                          // vtable 0x1b5e338, 0xa0 bytes
    NodeB(const NodeArg<ParentOf<N>>& arg, std::shared_ptr<ThingOf<N>> thing) : SceneNodeOf<N>(arg), mThing(thing) {}
    ~NodeB();
    std::shared_ptr<ThingOf<N>> mThing;                                                        // 0x58
    float m_68 = 0, m_6c = 0.5f;
    char _70[0x20];
    void* m_90 = nullptr;
    char _98[8];
};
struct Pose {
    nn::util::Vector3f mPosition = nn::util::Vector3f::ConstantZero;
    nn::util::Quaternion mRotation = nn::util::Quaternion::ConstantIdentity;
    nn::util::Vector3f mScale = nn::util::Vector3f::ConstantOne;
};
struct Skeleton; struct Clip;
struct ClipHolder { virtual ~ClipHolder(); std::shared_ptr<Clip> mClip; long _18; };      // vtable 0x1c473e0
struct Moved {                                                                            // vtable 0x1c472f8, dtor 0x10328e0
    virtual ~Moved();
    std::shared_ptr<Skeleton> m_8, m_18;
    void* m_28[4] = {};
    void* mMemory = nullptr;                                                              // 0x48, freed by the destructor
    void* m_50 = nullptr, *m_58 = nullptr;
    ClipHolder mHolder;                                                                   // 0x60
    Pose mPose;                                                                           // 0x80
    void *m_b0 = nullptr, *m_b8 = nullptr, *m_c0 = nullptr;
    char m_c8[0x25] = {};
    void* m_f0 = nullptr;
    int m_f8 = 0;
};
template <int N> struct NodeC : SceneNodeOf<N> {                                          // vtable 0x1c49d70, 0x1b0 bytes; out of line at 0x10592d0
    NodeC(const NodeArg<ParentOf<N>>& arg, std::shared_ptr<ThingOf<N>> thing) : SceneNodeOf<N>(arg), mThing(thing) {}
    ~NodeC();
    long _58;
    Moved mMoved;                                                                         // 0x60
    bool m_160 = false;
    int m_164 = 0x400;
    std::weak_ptr<ThingOf<N>> mThing;                                                     // 0x168
    char _178[0x28];
    void* m_1a0 = nullptr;
};
using nn::util::Vector3f; using nn::util::Quaternion;
template <int N> struct ShadowNode : SceneNodeOf<N> {                                     // vtable 0x1b5eee0, 0xf0 bytes
    ShadowNode(const NodeArg<ParentOf<N>>& arg) : SceneNodeOf<N>(arg) {}
    ~ShadowNode();
    std::weak_ptr<ThingOf<N>> m_58, m_68, m_78;
    const char* mName = "FakeShadowCircle";                                               // 0x88
    size_t m_90 = 0;
    void *m_98 = nullptr, *m_a0 = nullptr, *m_a8 = nullptr;
    Vector3f mScale = Vector3f::ConstantOne;                                              // 0xb0
    Quaternion mRotation = Quaternion::ConstantIdentity;                                  // 0xc0
    Vector3f mPosition = Vector3f::ConstantZero;                                          // 0xd0
    const char* m_e0 = "";
    bool m_e8 = true, m_e9 = false, m_ea = true;
};
template <int N> struct CallNode : SceneNodeOf<N> {                                       // vtable 0x1c26058, 0x100 bytes
    CallNode(const NodeArg<ParentOf<N>>& arg, std::shared_ptr<ThingOf<N>> thing) : SceneNodeOf<N>(arg), mThing(thing) {}
    ~CallNode();
    std::weak_ptr<ThingOf<N>> m_58, m_68;
    std::shared_ptr<ThingOf<N>> mThing;                                                        // 0x78
    void *m_88 = nullptr, *m_90 = nullptr;
    int m_98 = 0;
    std::function<void()> mFirst, mSecond;                                                // 0xa0, 0xd0
};
struct Handle { virtual ~Handle(); void *m_8 = nullptr, *m_10 = nullptr, *m_18 = nullptr; bool m_20 = false, m_21 = false, m_22 = false; int m_24 = 0, m_28 = 0; };      // vtable 0x1c352f0
template <int N> struct HandleNode : SceneNodeOf<N> {                                     // vtable 0x1c49840, 0xa0 bytes
    HandleNode(const NodeArg<ParentOf<N>>& arg, std::shared_ptr<ThingOf<N>> thing) : SceneNodeOf<N>(arg), mThing(thing) {}
    ~HandleNode();
    Handle mHandle;                                                                       // 0x58
    bool m_88 = false;
    int m_8c = 0x400;
    std::weak_ptr<ThingOf<N>> mThing;                                                          // 0x90
};
template <int N> struct SourceOf { std::shared_ptr<ThingOf<N>> mThing; void* mMore; };
template <int N> struct OwnerOf;
template <int N> struct SourceNode : SceneNodeOf<N> {                                     // vtable 0x1c492a0, 0x90 bytes
    SourceNode(const NodeArg<ParentOf<N>>& arg, SourceOf<N> source, std::weak_ptr<OwnerOf<N>> owner) : SceneNodeOf<N>(arg), mSource(source), mOwner(owner) {}
    ~SourceNode();
    SourceOf<N> mSource;                                                                       // 0x58
    void *m_70 = nullptr, *m_78 = nullptr;
    std::weak_ptr<OwnerOf<N>> mOwner;                                                         // 0x80
};
template <int N> struct RangeNode : SceneNodeOf<N> {                                      // vtable 0x1b5e400, 0xe0 bytes
    RangeNode(const NodeArg<ParentOf<N>>& arg) : SceneNodeOf<N>(arg) {}
    ~RangeNode();
    int m_58 = 0;
    Vector3f mLow{1.1754943508222875e-38,1.1754943508222875e-38,1.1754943508222875e-38}, mHigh{3.4028234663852886e+38,3.4028234663852886e+38,3.4028234663852886e+38}, m_80 = Vector3f::ConstantZero;                       // 0x60, 0x70
    int m_90 = 0;
    bool m_94 = false, m_95 = false;
    std::function<void()> mCall;                                                          // 0xa0
    int m_d0 = 0;
};
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> addPart(Node* parent, const Name& name, const A&... a) { return appendPart<T>(parent, name, a...); }
template <class T, class... A> __attribute__((used)) void useAddPart(Node* parent, const Name& name, const A&... a) { addPart<T>(parent, name, a...); addPart<T>(parent, name, a...); }
// family 0x01771b0 _ZN3per7addPartINS_5NodeAILi91EEEJNSt3__110shared_ptrINS_7ThingOfILi91EEEEEEEENS4_IT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<NodeA<91>>(Node*, const Name&, const std::shared_ptr<ThingOf<91>>&);
// OPEN: 0x093c600 _ZN3per7addPartINS_5NodeBILi92EEEJNSt3__110shared_ptrINS_7ThingOfILi92EEEEEEEENS4_IT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<NodeB<92>>(Node*, const Name&, const std::shared_ptr<ThingOf<92>>&);
// OPEN: 0x0177a70 _ZN3per7addPartINS_5NodeCILi93EEEJNSt3__110shared_ptrINS_7ThingOfILi93EEEEEEEENS4_IT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<NodeC<93>>(Node*, const Name&, const std::shared_ptr<ThingOf<93>>&);
// OPEN: 0x09662e0 _ZN3per7addPartINS_5NodeCILi94EEEJNSt3__110shared_ptrINS_7ThingOfILi94EEEEEEEENS4_IT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<NodeC<94>>(Node*, const Name&, const std::shared_ptr<ThingOf<94>>&);
// OPEN: 0x0303140 _ZN3per7addPartINS_10ShadowNodeILi95EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<ShadowNode<95>>(Node*, const Name&);
// family 0x0e24ae0 _ZN3per7addPartINS_8CallNodeILi97EEEJNSt3__110shared_ptrINS_7ThingOfILi97EEEEEEEENS4_IT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<CallNode<97>>(Node*, const Name&, const std::shared_ptr<ThingOf<97>>&);
// family 0x01769b0 _ZN3per7addPartINS_10HandleNodeILi98EEEJNSt3__110shared_ptrINS_7ThingOfILi98EEEEEEEENS4_IT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<HandleNode<98>>(Node*, const Name&, const std::shared_ptr<ThingOf<98>>&);
// OPEN: 0x0133dd0 _ZN3per7addPartINS_10SourceNodeILi99EEEJNS_8SourceOfILi99EEENSt3__18weak_ptrINS_7OwnerOfILi99EEEEEEEENS5_10shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<SourceNode<99>>(Node*, const Name&, const SourceOf<99>&, const std::weak_ptr<OwnerOf<99>>&);
// OPEN: 0x093ce20 _ZN3per7addPartINS_9RangeNodeILi100EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useAddPart<RangeNode<100>>(Node*, const Name&);
}
