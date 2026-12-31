// The set-up functions of actor/SetUp.h in which the compiler put all of addPart: the test of the name, the constructor of the
// component, its first calls and the entry in the list of children. Everything has a number, so that each function has its own
// run counts. Names are guesses.
#pragma once
#include "actor/SetUp.h"

bool addChild(Node* parent, Node* child);                           // 0x0fa9f10

namespace field {
struct Model : Node {                                               // a component that shows a model
    Model(NOESCAPE const void* node, NOESCAPE const Name& model, NOESCAPE const Name& motion);     // 0x0943e90
    virtual ~Model();                                               // 0x0944b50
    char _88[0x1d8 - 0x88];
    std::shared_ptr<void> mLoading;                                 // 0x1d8, the type is set where it is used
    char _1e8[0x2e0 - 0x1e8];
};
template <int N> struct Place { template <class T> static std::shared_ptr<typename After<Loaded<N>>::Ending>& loading(T* p) { return reinterpret_cast<std::shared_ptr<typename After<Loaded<N>>::Ending>&>(p->mLoading); } };
template <int N> struct Owner : Node {};
template <int N> MAKER std::shared_ptr<Owner<N>> ownerOf(const std::weak_ptr<Object>& p) { return sharedFrom<Owner<N>>(p); }      // 0x0021470

template <int N> struct Held : Model { using Model::Model; };       // stands for the class of the member that keeps the component
template <int N> struct Entered : Held<N> { using Held<N>::Held; };              // stands for the class that the object manager takes
template <int N> struct Any : Entered<N> { using Entered<N>::Entered; };         // stands for the class of the pointers that are tested
template <int N> inline bool alive(std::shared_ptr<Any<N>> p) { return p && !(p->mFlags & ObjectFlags::cDead); }
template <int N> void enterInto(ObjectManager&, const std::shared_ptr<Entered<N>>&);                              // 0x0fae3a0
template <int N> inline void begin(Object* p) {
    if (!(p->mFlags & (ObjectFlags::cReady | ObjectFlags::cDead))) {
        p->enterLists();
        p->v4();
        if (!(p->mFlags & ObjectFlags::cDead)) p->mFlags |= ObjectFlags::cReady;
    }
}
template <int N> inline bool active(const Node* p) { return (p->mFlags & ObjectFlags::cActiveMask) == ObjectFlags::cActive; }
template <int N> inline void setParentActive(Node* p, bool on) {
    bool was = active<N>(p);
    if (on) p->mFlags |= ObjectFlags::cParentActive;
    else p->mFlags &= ~ObjectFlags::cParentActive;
    if (was != active<N>(p)) p->v10();
}
template <int N> struct Manager : ObjectManager {                   // ObjectManager::instance() with run counts of its own
    static ObjectManager& get() {
        if (!sInstance) sInstance = std::unique_ptr<ObjectManager, void (*)(ObjectManager*)>(new ObjectManager, ObjectManager::destroy);
        return *sInstance;
    }
};

// The new object itself, then the object as a child of `parent`, see actor/Kid.h.
template <int N, class T, class... A> inline std::shared_ptr<T> makeHere(const NodeArg<Owner<N>>& node, const A&... a) { return std::shared_ptr<T>(new T(node, a...)); }
template <int N, class T, class... A> inline std::shared_ptr<T> createHere(const Node* parent, const Name& name, const A&... a) {
    if (parent->hasChildNamed(name)) return {};
    NodeArg<Owner<N>> arg(name, ownerOf<N>(parent->weak_from()));
    std::shared_ptr<T> obj = makeHere<N, T>(arg, a...);
    if (!alive<N>(obj)) return {};
    begin<N>(obj.get());
    if (!alive<N>(obj)) return {};
    setParentActive<N>(obj.get(), active<N>(parent));
    return obj;
}
template <int N, class T, class... A> inline std::shared_ptr<T> addHere(Node* parent, const Name& name, const A&... a) {
    if (parent->mFlags & ObjectFlags::cClosed) return {};
    std::shared_ptr<T> obj = createHere<N, T>(parent, name, a...);
    if (!alive<N>(obj)) return {};
    enterInto<N>(Manager<N>::get(), obj);
    if (parent->mFlags & ObjectFlags::cDead) destroy(obj.get());
    if (!addChild(parent, obj.get())) {
        destroy(obj.get());
        return {};
    }
    return obj;
}

template <int N> struct Text;                                       // the names of the component and of its model
#define TEXT(N, part, model) template <> struct Text<N> { static Name partName() { return Name(part, 3); } static Name modelName() { return Name(model, sizeof model - 1); } };
struct None {};
struct Two {                                                        // what some of them have behind the model, not known; nothing is released
    void *_0 = nullptr, *_8 = nullptr, *_10 = nullptr, *_18 = nullptr, *_20 = nullptr;
    char _28[8];                                                    // nothing of it is set
};
template <int N, class X = None> struct Comp : Any<N> {
    Comp(const NodeArg<Owner<N>>& node) : Any<N>(&node, Text<N>::modelName(), Name(nullptr, 0)) {}
    X mMore;
};
template <int N> struct Comp<N, None> : Any<N> {
    Comp(const NodeArg<Owner<N>>& node) : Any<N>(&node, Text<N>::modelName(), Name(nullptr, 0)) {}
};
}
