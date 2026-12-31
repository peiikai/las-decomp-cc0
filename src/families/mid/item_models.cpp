// Characters that hold up an item: creates its model and tells the character when the model is loaded. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/Factory.h"
#include "actor/std.h"
#include "actor/Ui.h"

namespace per {
template <int N, int cItem> struct Holder;
struct Place : Object {};                         // guess: what the model hangs below
template <int N> struct Owner : Place { static const Type& type() { return TypeOf<Owner>::get(); } };
#define HELD(T) \
namespace std { inline namespace __1 { template <> __attribute__((noinline)) inline shared_ptr<T>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } }}
using Holder1 = Holder<1, 0x25>; using Holder2 = Holder<2, 0x28>; using Holder3 = Holder<3, 0x1f>; using Holder4 = Holder<4, 0>;
}
HELD(per::Holder1) HELD(per::Holder2) HELD(per::Holder3) HELD(per::Holder4)
HELD(per::Owner<1>) HELD(per::Owner<2>) HELD(per::Owner<3>) HELD(per::Owner<4>)

namespace per {
struct Resources;
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
// Waitable and whenEnded of actor/Ui.h with run counts of their own.
struct ModelEnd { virtual ~ModelEnd(); virtual Signal& ended(); };
struct Model : virtual Base1, virtual Base2, virtual ModelEnd {};
inline void whenModelEnds(std::shared_ptr<ModelEnd> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}

// sharedFrom and dynamicPointerCast, kept as functions (0x98d300, 0x98d430).
template <class T> __attribute__((noinline)) std::shared_ptr<T> selfOf(const std::weak_ptr<Object>& p) { return dynamicPointerCast<T>(std::shared_ptr<Object>(p)); }
template <class T> __attribute__((noinline)) std::shared_ptr<T> ownerOf(const Node* node) { return dynamicPointerCast<T>(node->mParent.lock()); }

std::shared_ptr<Model> newModel();
void addModel(std::shared_ptr<Model>* out, const std::shared_ptr<Place>& parent, const Name& name, const Resources* resources, int item);
__attribute__((noinline)) std::shared_ptr<Model> makeModel(const std::shared_ptr<Place>& parent, const Name& name, const std::shared_ptr<const Resources>& resources, int item) {     // 0x8d3670, body not written here
    std::shared_ptr<Model> made = newModel();
    addModel(&made, parent, name, resources.get(), item);
    return made;
}
__attribute__((used)) void useModel(const std::shared_ptr<Place>& parent, const Name& name, const std::shared_ptr<const Resources>& resources, int item) { makeModel(parent, name, resources, item); }
template <class T> struct ModelReady { std::shared_ptr<T> mSelf; void operator()() const; };
template <class T> struct ModelsReady { std::shared_ptr<T> mSelf; int mSlot; void operator()() const; };
template <int N, int cItem> struct Holder : Node {
    static const Type& type() { return TypeOf<Holder>::get(); }
    char _88[0xd8 - 0x88];
    std::shared_ptr<Resources> mResources;       // 0xd8
    char _e8[0x2e0 - 0xe8];
    std::shared_ptr<Model> mModel;               // 0x2e0, one class has several
    std::shared_ptr<Model>& model(unsigned slot) { return (&mModel)[slot]; }
    std::shared_ptr<Resources> resources() const { return mResources; }
    std::shared_ptr<ModelEnd> createModel();
    std::shared_ptr<ModelEnd> createModels(unsigned slot, int item, const Name& name);
};
template <int N, int cItem> __attribute__((noinline)) std::shared_ptr<ModelEnd> Holder<N, cItem>::createModel() {
    std::shared_ptr<Holder> self = selfOf<Holder>(this->weak_from());
    mModel = makeModel(ownerOf<Owner<N>>(this), Name("ItemModel", 9), resources(), cItem);
    whenModelEnds(mModel, ModelReady<Holder>{self});
    return mModel;
}
template <int N, int cItem> __attribute__((noinline)) std::shared_ptr<ModelEnd> Holder<N, cItem>::createModels(unsigned slot, int item, const Name& name) {
    std::shared_ptr<Holder> self = selfOf<Holder>(this->weak_from());
    model(slot) = makeModel(ownerOf<Owner<N>>(this), name, resources(), item);
    whenModelEnds(model(slot), ModelsReady<Holder>{self, int(slot)});
    return model(slot);
}
template <class T> __attribute__((used)) void useHolder(T* a) { a->createModel(); a->createModel(); }
template void useHolder(Holder1*);
template void useHolder(Holder2*);
template void useHolder(Holder3*);
__attribute__((used)) void useHolders(Holder4* a, unsigned slot, int item, const Name& name) { a->createModels(slot, item, name); a->createModels(slot, item, name); }
}
// family 0x098cdd0 _ZN3per6HolderILi1ELi37EE11createModelEv
// family 0x09fa070 _ZN3per6HolderILi2ELi40EE11createModelEv
// family 0x0a2d950 _ZN3per6HolderILi3ELi31EE11createModelEv
// OPEN: 0x0a404c0 _ZN3per6HolderILi4ELi0EE12createModelsEjiRK4Name
