// Creating a part of an object and putting it in front of another one: classes whose constructor is a function of its own (parts_made.cpp
// has those that are appended). Names are guesses.
// build: lto
#include "actor/Part.h"
#include "nn/Vector3f.h"
#include <vector>

struct Holder;                                   // whose part it is; a guess

namespace per {
using nn::util::Vector3f;
struct __attribute__((visibility("default"))) alignas(16) Quaternion { float x, y, z, w; static const Quaternion cIdentity; };             // stands for nn::util::Quaternion
struct Setup;                                    // what the constructors get besides the name, not known
struct Shape { char _0[0x10]; int mValues; };    // the constructor gets the second half
struct Source { std::shared_ptr<Setup> mObject; void* mMore; };
template <int N> void setUpPart(Node* p, const NodeArg<ParentOf<N>>& arg, Setup* object, void* more, int a, int b, void* owner);
template <int N, int cSize> struct InsertedPart : PartOf<N> {
    InsertedPart(const NodeArg<ParentOf<N>>& arg, const Setup& setup);                                   // 0x00cecf0, 0x00e0f70
    InsertedPart(const NodeArg<ParentOf<N>>& arg, const Setup& setup, const Shape& shape) : InsertedPart(arg, setup, shape.mValues) {}
    InsertedPart(const NodeArg<ParentOf<N>>& arg, const Setup& setup, const int& values);                // 0x10b6dc0
    // 0x104d610, only what the caller sees of it: the function reads its parameters and keeps nothing of them.
    __attribute__((noinline)) InsertedPart(const NodeArg<ParentOf<N>>& arg, Source source, int a, int b, std::weak_ptr<Holder> owner) {
        setUpPart(this, arg, source.mObject.get(), source.mMore, a, b, reinterpret_cast<void* const*>(&owner)[0]);
    }
    virtual ~InsertedPart();
    char _88[cSize - 0x88];
};
// family 0x0043220 _ZN3per10insertPartINS_12InsertedPartILi101ELi61760EEEJNS_5SetupEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_INS6_6BeforeEEEDpRKT0_
template void useInsertPart<InsertedPart<101, 0xf140>>(Node*, const Name&, const std::shared_ptr<BeforeOf<101>>&, const Setup&);
// family 0x00869f0 _ZN3per10insertPartINS_12InsertedPartILi102ELi1200EEEJNS_5SetupEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS5_INS6_6BeforeEEEDpRKT0_
template void useInsertPart<InsertedPart<102, 0x4b0>>(Node*, const Name&, const std::shared_ptr<BeforeOf<102>>&, const Setup&);
// family 0x0138000 _ZN3per10insertPartINS_12InsertedPartILi103ELi480EEEJNS_5SetupENS_5ShapeEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS6_INS7_6BeforeEEEDpRKT0_
template void useInsertPart<InsertedPart<103, 0x1e0>>(Node*, const Name&, const std::shared_ptr<BeforeOf<103>>&, const Setup&, const Shape&);
// family 0x05aab20 _ZN3per10insertPartINS_12InsertedPartILi104ELi784EEEJNS_6SourceEiiNSt3__18weak_ptrI6HolderEEEEENS4_10shared_ptrIT_EEP4NodeRK4NameRKNS8_INS9_6BeforeEEEDpRKT0_
template void useInsertPart<InsertedPart<104, 0x310>>(Node*, const Name&, const std::shared_ptr<BeforeOf<104>>&, const Source&, const int&, const int&, const std::weak_ptr<Holder>&);

// The constructor stands in the function.
template <int N> struct alignas(16) Component : PartOf<N> {
    Component(const NodeArg<ParentOf<N>>& arg);                              // 0x0fb5670
    virtual ~Component();
    char _88[0x148 - 0x88];
};
#define ARG const NodeArg<ParentOf<N>>& arg
template <int N> struct PlainComponent : Component<N> { PlainComponent(ARG); ~PlainComponent(); int m_148; };
template <int N> struct FlagComponent : Component<N> {                  // vtable 0x1bcbf78
    FlagComponent(ARG) : Component<N>(arg) {}
    ~FlagComponent();
    int m_148 = 0;
    bool m_14c = false, m_14d = false, m_14e = false;
};
template <int N> struct CallComponent : Component<N> {                  // vtable 0x1b5e1c0
    CallComponent(ARG) : Component<N>(arg) {}
    ~CallComponent();
    int mGroup = 0x27;
    std::function<void()> mCall;                 // 0x150
    int m_180 = 0;
};
struct QueryBase { virtual ~QueryBase(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); char _8[0xd0 - 8]; };
struct QueryResult { virtual ~QueryResult(); };
struct Query : QueryBase, QueryResult { Query() noexcept; ~Query(); char _d8[0xf0 - 0xd8]; alignas(16) char _f0[0x23]; };                 // 0x10e0670
struct ComponentQuery : Query { ~ComponentQuery(); bool m_113 = false; int m_114 = 0; };         // vtable 0x1c30aa0
template <int N> struct QueryComponent : Component<N> {                 // vtable 0x1b58f68
    QueryComponent(ARG) : Component<N>(arg) {}
    ~QueryComponent();
    alignas(16) ComponentQuery mQuery;           // 0x150
    bool m_270 = false;
};
template <int N> struct PairComponent : Component<N> {                  // vtable 0x1c26c78
    PairComponent(ARG, const std::shared_ptr<Object>& a, const std::shared_ptr<Object>& b, int kind) : Component<N>(arg), mFirst(a), mSecond(b), mKind(kind) {}
    ~PairComponent();
    std::shared_ptr<Object> mFirst, mSecond;     // 0x148, 0x158
    void* m_168 = nullptr;
    int mKind;                                   // 0x170
    float m_174 = 0.1f;
    int m_178 = 0, m_17c = 0;
    bool m_180 = true, m_181 = true, m_182 = false, m_183 = false, m_184 = false;
};
template <int N> struct CurveComponent : Component<N> {                 // vtable 0x1b5f038
    CurveComponent(ARG) : Component<N>(arg) {}
    ~CurveComponent();
    int m_148 = 0x2774, m_14c, m_150 = 0;
    Vector3f mStartX{7, 7, 7}, mScaleX = Vector3f::ConstantOne, mRateX{0.25f, 0.25f, 0.25f}; int m_190 = 0;      // 0x160
    Vector3f mStartY{7, 7, 7}, mScaleY = Vector3f::ConstantOne, mRateY{0.25f, 0.25f, 0.25f}; int m_1d0 = 0;      // 0x1a0
    Vector3f mStartZ{7, 7, 7}, mScaleZ = Vector3f::ConstantOne, mRateZ{0.25f, 0.25f, 0.25f}; int m_210 = 0; int m_214 = 0;      // 0x1e0
    Vector3f m_220 = Vector3f::ConstantZero, m_230 = Vector3f::ConstantZero;
};
template <int N> struct ViewComponent : Component<N> {                  // vtable 0x1b5a460
    ViewComponent(ARG) : Component<N>(arg) {
        for (int i = 0; i < 15; i++) mItems[i].mFirst = nullptr;
        for (int i = 0; i < 15; i++) mItems[i].mSecond = nullptr;
        m_340 = 15;
    }
    ~ViewComponent();
    alignas(16) std::vector<void*> mList;        // 0x150
    Vector3f m_170 = Vector3f::ConstantZero;
    Quaternion m_180 = Quaternion::cIdentity;
    Vector3f m_190 = Vector3f::ConstantOne;
    float m_1a0 = 10.0f, mAngle = 0.34906587f, mNear = 0.1f, mFar = 4096.0f, mAspect = 16.0f / 9.0f;
    char _1b4[0x250 - 0x1b4];
    struct { void *mFirst, *mSecond; } mItems[15];
    int m_340;
};
#undef ARG
// family 0x0020d10 _ZN3per10insertPartINS_14PlainComponentILi105EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_INS5_6BeforeEEEDpRKT0_
template void useInsertPart<PlainComponent<105>>(Node*, const Name&, const std::shared_ptr<BeforeOf<105>>&);
// family 0x0087140 _ZN3per10insertPartINS_13FlagComponentILi106EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_INS5_6BeforeEEEDpRKT0_
template void useInsertPart<FlagComponent<106>>(Node*, const Name&, const std::shared_ptr<BeforeOf<106>>&);
// family 0x095ea30 _ZN3per10insertPartINS_13CallComponentILi107EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_INS5_6BeforeEEEDpRKT0_
template void useInsertPart<CallComponent<107>>(Node*, const Name&, const std::shared_ptr<BeforeOf<107>>&);
// family 0x0035e00 _ZN3per10insertPartINS_14QueryComponentILi108EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_INS5_6BeforeEEEDpRKT0_
template void useInsertPart<QueryComponent<108>>(Node*, const Name&, const std::shared_ptr<BeforeOf<108>>&);
// family 0x09790e0 _ZN3per10insertPartINS_13PairComponentILi109EEEJNSt3__110shared_ptrI6ObjectEES6_iEEENS4_IT_EEP4NodeRK4NameRKNS4_INS7_6BeforeEEEDpRKT0_
template void useInsertPart<PairComponent<109>>(Node*, const Name&, const std::shared_ptr<BeforeOf<109>>&, const std::shared_ptr<Object>&, const std::shared_ptr<Object>&, const int&);
// family 0x00c6320 _ZN3per10insertPartINS_14CurveComponentILi110EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_INS5_6BeforeEEEDpRKT0_
template void useInsertPart<CurveComponent<110>>(Node*, const Name&, const std::shared_ptr<BeforeOf<110>>&);
// family 0x00c6b00 _ZN3per10insertPartINS_13ViewComponentILi111EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS4_INS5_6BeforeEEEDpRKT0_
template void useInsertPart<ViewComponent<111>>(Node*, const Name&, const std::shared_ptr<BeforeOf<111>>&);
}
