// More of the objects that own an "Npc" component (families/lib/npc.cpp): here the function that goes on later keeps only the init object.
// Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"

namespace per { struct Npc; struct Npc2; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Npc>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }         // 0x098bd10
template <> __attribute__((noinline)) inline shared_ptr<per::Npc2>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }        // 0x096b7a0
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
// The same as whenEnded of actor/Ui.h. T is the class of the component: every class had run counts of its own.
template <class T> struct Loading { virtual ~Loading(); virtual Signal& ended(); };
template <class T> inline void whenLoaded(std::shared_ptr<Loading<T>> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}

template <class T> struct AnyNpc : Node {
    char _88[0x1d8 - 0x88];
    std::shared_ptr<Loading<T>> mLoading;        // 0x1d8, guess: ends when everything is loaded
};
struct Npc : AnyNpc<Npc> {};
struct Npc2 : AnyNpc<Npc2> {};
template <class T> T* newNpc(Node* parent, const Name& name);
template <class T> __attribute__((noinline)) inline std::shared_ptr<T> addNpc(Node* parent, const Name& name) { return std::shared_ptr<T>(newNpc<T>(parent, name)); }   // 0x098bd70, 0x096b560, shortened here

template <class T> struct Ready { std::shared_ptr<DeferredInit> mInit; void operator()() const; };     // guess: tells the init object that the loading is done
template <int cAt> struct PartName { static constexpr const char* cText = "Npc"; };
template <> struct PartName<0x380> { static constexpr const char* cText = "Obj"; };
template <class T, class M, int cAt = 0x2a8> struct Character : Node {        // M: the class the member points to; cAt: where the member is
    char _88[cAt - 0x88];
    std::shared_ptr<M> mNpc;
    void setUp();
};
template <class T, class M, int cAt> __attribute__((used)) void Character<T, M, cAt>::setUp() {
    std::shared_ptr<DeferredInit> init = addDeferredInit(this, Name("DeferredInit", 12));
    mNpc = addNpc<T>(this, Name(PartName<cAt>::cText, 3));
    if (!mNpc) {                                 // not if / else: the order of the clean-up blocks shows it
        destroy(this);
        return;
    }
    whenLoaded<T>(mNpc->mLoading, Ready<T>{init});
}
// family 0x098b5a0 _ZN3per9CharacterINS_3NpcES1_Li680EE5setUpEv
template struct Character<Npc, Npc>;
// family 0x0a47d50 _ZN3per9CharacterINS_3NpcES1_Li696EE5setUpEv
template struct Character<Npc, Npc, 0x2b8>;
// family 0x0bc4960 _ZN3per9CharacterINS_3NpcES1_Li896EE5setUpEv
template struct Character<Npc, Npc, 0x380>;      // the thing named "UnevenSwitch"
// Here the member points to the base class. Matches when ~function<void()> has the counts 1000 999 0 (config/profile.csv has 1000 1000 0).
// family 0x096ad90 _ZN3per9CharacterINS_4Npc2ENS_6AnyNpcIS1_EELi680EE5setUpEv
template struct Character<Npc2, AnyNpc<Npc2>>;
}
