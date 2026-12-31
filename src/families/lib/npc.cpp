// Objects that own an "Npc" component (guess: the characters): adds the component and goes on when it is ready.
// Every such class has its own copy. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"

namespace per { struct Character; struct Npc; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Character>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // 0x0a31bc0
template <> __attribute__((noinline)) inline shared_ptr<per::Npc>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }         // 0x0a32a10
}}
#include "actor/Ui.h"
#include "actor/Factory.h"

void addInto(std::shared_ptr<DeferredInit>* out, Node* parent, const Name& name);
__attribute__((noinline)) inline std::shared_ptr<DeferredInit> addDeferredInit(Node* parent, const Name& name) {          // 0x003b920, body not written here
    std::shared_ptr<DeferredInit> made;
    addInto(&made, parent, name);
    return made;
}

namespace per {
// The same as whenEnded of actor/Ui.h, but for another type: its counts are different.
struct Loading { virtual ~Loading(); virtual Signal& ended(); };
inline void whenLoaded(std::shared_ptr<Loading> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}

struct Npc : Node {
    char _88[0x1d8 - 0x88];
    std::shared_ptr<Loading> mLoading;           // 0x1d8, guess: ends when everything is loaded
};
Npc* newNpc(Node* parent, const Name& name);
__attribute__((noinline)) inline std::shared_ptr<Npc> addNpc(Node* parent, const Name& name) {                            // 0x0a32a70, shortened here: the real body is in component/add.cpp
    return std::shared_ptr<Npc>(newNpc(parent, name));
}

struct Character : Node {
    static const Type& type() { return TypeOf<Character>::get(); }
    char _88[0x2a8 - 0x88];
    std::shared_ptr<Npc> mNpc;                   // 0x2a8
    void setUp();
    void onLoaded(DeferredInit* init);           // guess
};
struct OnLoaded { std::shared_ptr<Character> mSelf; std::shared_ptr<DeferredInit> mInit; void operator()() const { mSelf->onLoaded(mInit.get()); } };

__attribute__((used)) void Character::setUp() {
    std::shared_ptr<Character> self = sharedFrom<Character>(weak_from());
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12));
    mNpc = addNpc(this, Name("Npc", 3));
    if (mNpc) whenLoaded(mNpc->mLoading, OnLoaded{self, init});
    else destroy(this);
}
__attribute__((used)) std::shared_ptr<Character> characterOf(const Node* n) { return sharedFrom<Character>(n->weak_from()); }   // some other user
}
// family 0x0a31e90 _ZN3per9Character5setUpEv
