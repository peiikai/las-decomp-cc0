// build: lto types.cpp
// flags: -g
// Members that the game writes again for every actor class. The class names are guesses; see include/lib/actor.h.
#include "lib/actor.h"

#define KEEP __attribute__((used))

namespace per {
template <int N> struct Thing : Kind<Thing<N>, std::conditional_t<(N & 3) == 3, Listed, Actor>> {          // N tells the classes apart, nothing else
    ~Thing() override;
    void update();
    bool isKindOf(const Type& t) const override; // see Species and the others below
    void enterLists() override;
};

// Put into the second list (0x31e20) or only looked up (0x417b0: the call that used the result is empty in this class).
template <> KEEP void Thing<1>::enterLists() { ObjectManager::instance().enter(sharedFrom<Thing>(weak_from())); }
template <> KEEP void Thing<2>::enterLists() { ObjectManager::instance().enterNone(sharedFrom<Thing>(weak_from())); }
template <> KEEP void Thing<3>::enterLists() { ObjectManager::instance().enterDefault(sharedFrom<Thing>(weak_from())); }
template <> KEEP void Thing<4>::enterLists() { ObjectManager::instance().enterNone(sharedFrom<Thing>(weak_from())); }

// The same for classes that never ran in the profiling session (profile.csv).
template <> KEEP void Thing<5>::enterLists() { ObjectManager::instance().enter(sharedFrom<Thing>(weak_from())); }
template <> KEEP void Thing<6>::enterLists() { ObjectManager::instance().enterNone(sharedFrom<Thing>(weak_from())); }
template <> KEEP void Thing<7>::enterLists() { ObjectManager::instance().enterDefault(sharedFrom<Thing>(weak_from())); }
template <> KEEP void Thing<8>::enterLists() { ObjectManager::instance().enterNone(sharedFrom<Thing>(weak_from())); }

// Called once more, so that adding stays a function of its own (0x320a0, 0x397d0).
KEEP void again(ObjectList& l, const std::shared_ptr<Thing<5>>& p, const std::shared_ptr<Thing<7>>& q) { l.add(p); l.addDefault(q); }

void use(const std::shared_ptr<Object>&);
template <int N> KEEP void leaveLists(const Object& o) { use(sharedFrom<Thing<N>>(o.weak_from())); }
template <int N> KEEP const Type& typeOf() { return Thing<N>::type(); }
template <int N> KEEP void construct(void* p) { new (p) Thing<N>; leaveLists<N>(*(Object*)p); typeOf<N>();  }
template void construct<1>(void*); template void construct<2>(void*); template void construct<3>(void*); template void construct<4>(void*);
template void construct<5>(void*); template void construct<6>(void*); template void construct<7>(void*); template void construct<8>(void*);
}

namespace per {
// The state machine that most actors have: a number, the one before it, and a counter that starts again on each change.
struct StateMachine {
    virtual ~StateMachine();
    int mFrames;                                 // 0x8
    unsigned char mFlag;                         // 0xc
    unsigned char mState;                        // 0xd: 0xff before the first update
    unsigned char mPrevious;                     // 0xe

    void leave(unsigned char next);              // three switches, one for each class
    void enter(unsigned char previous);
    void run();
    void change(unsigned char state);
    void update();
};
KEEP void StateMachine::change(unsigned char state) {            // 0x52a30
    leave(state);
    mPrevious = mState;
    mState = state;
    mFrames = 0;
    mFlag = 0;
    enter(mPrevious);
}
KEEP void StateMachine::update() {                               // 0x51fb0
    if (mState == 0xff) change(0);
    run();
    ++mFrames;
}

// An object with nothing but its own destructor behind std::make_shared (0x34120, 0x34150; 0x14ad90 with smaller alignment).
struct alignas(16) Body { ~Body(); };
struct SmallBody { ~SmallBody(); void* _0; };
KEEP std::shared_ptr<void> makeBody() { return std::make_shared<Body>(); }
KEEP std::shared_ptr<void> makeSmallBody() { return std::make_shared<SmallBody>(); }

// Only a shared_ptr of its own on top of a large base class (0x365f0, 0x36680).
struct alignas(16) LargeBase { virtual ~LargeBase(); char _8[0x2a0]; };
struct Large : LargeBase { std::shared_ptr<Thing<1>> mPart; };      // 0x2a8
KEEP std::shared_ptr<void> makeLarge() { return std::make_shared<Large>(); }

// The reference count of an object that was made with new: shared_ptr(T*) deletes it through its virtual destructor (0x21600).
template <int N> struct Owned { virtual int v0(); virtual void v1(); virtual ~Owned(); };
KEEP std::shared_ptr<Owned<1>> own(Owned<1>* p) { return std::shared_ptr<Owned<1>>(p); }

struct Holder { virtual ~Holder() = default; };
struct Shared { std::shared_ptr<Actor> p; };
struct SharedHolder : Holder, Shared {};         // 0x46000, 0x46060
KEEP Holder* makeHolder() { return new SharedHolder; }

// isKindOf of the enemies: every kind has one or two base classes of its own between Enemy and the class itself
// (0x90b80, 0x181bb0; 0x370d0, 0x15fb20 and 0x162280 for the kinds that never ran), and two classes with three shared bases (0x96bff0, 0x31cd0).
template <int N> struct Species : Kind<Species<N>, Enemy> { ~Species() override; };
template <int N> struct Breed : Kind<Breed<N>, Species<N>> { ~Breed() override; };
template <int N> struct Member : Kind<Member<N>, Species<N>> { ~Member() override; };
template <int N> struct Purebred : Kind<Purebred<N>, Breed<N>> { ~Purebred() override; };
template <int N> struct Resident : Kind<Resident<N>, Villager> { ~Resident() override; };   // 0x1ae460, 0x179990
template <int N> struct Prop : Kind<Prop<N>, std::conditional_t<N == 6, Living, Scenery>> { ~Prop() override; };

// The same code for enemies and villagers, apart from the base class they ask:
    // family 0x015fb20 _ZNK4KindIN3per8PurebredILi5EEENS0_5BreedILi5EEEE8isKindOfERK4Type
    // family 0x0179990 _ZNK4KindIN3per8ResidentILi5EEE8VillagerE8isKindOfERK4Type
    // family 0x01ae460 _ZNK4KindIN3per8ResidentILi1EEE8VillagerE8isKindOfERK4Type
    // family 0x0090b80 _ZNK4KindIN3per6MemberILi1EEENS0_7SpeciesILi1EEEE8isKindOfERK4Type
template <class T> void* made() { return new T; }
KEEP void* (*const gMakers[])() = {made<Member<1>>, made<Purebred<5>>, made<Breed<5>>, made<Purebred<2>>, made<Species<1>>, made<Species<2>>, made<Species<5>>, made<Resident<1>>, made<Resident<5>>, made<Resident<2>>, made<Resident<3>>, made<Resident<4>>,   // with fewer classes the inliner puts Villager::isA into each
    made<Villager>, made<Prop<5>>, made<Prop<6>>, made<Prop<1>>};

struct A; struct B;
KEEP void* makeType() { return new TypeWithBase<A, B>; }
KEEP void* makeType2() { return new TypeWithBase<B, Thing<5>>; }
}

// Matched against the game (one address of each family):
// family 0x0031f70 _Z10sharedFromIN3per5ThingILi5EEEENSt3__110shared_ptrIT_EERKNS3_8weak_ptrI6ObjectEE
// family 0x0021470 _Z10sharedFromIN3per5ThingILi1EEEENSt3__110shared_ptrIT_EERKNS3_8weak_ptrI6ObjectEE
// family 0x00197c0 _ZN6TypeOfIN3per4PropILi5EEEE3getEv
// family 0x00417b0 _ZN3per5ThingILi6EE10enterListsEv
// family 0x0031e20 _ZN3per5ThingILi5EE10enterListsEv
// family 0x0031cd0 _ZNK4KindIN3per4PropILi6EEE6LivingE8isKindOfERK4Type
// family 0x015b6c0 _ZNK4KindIN3per7SpeciesILi5EEE5EnemyE8isKindOfERK4Type
// family 0x0006770 _ZNSt3__110__function6__funcIZN10ObjectList3addIN3per5ThingILi1EEEEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISC_EEF6JobPtrvEE18destroy_deallocateEv
// family 0x001e420 _ZN3per6typeOfILi1EEERK4Typev
// family 0x0162280 _ZN4KindIN3per5BreedILi5EEENS0_7SpeciesILi5EEEE3isAERK4Type
// family 0x00397d0 _ZN10ObjectList10addDefaultIN3per5ThingILi7EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x0034150 _ZNSt3__120__shared_ptr_emplaceIN3per4BodyENS_9allocatorIS2_EEED0Ev
// family 0x0034120 _ZNSt3__120__shared_ptr_emplaceIN3per4BodyENS_9allocatorIS2_EEED2Ev
// family 0x017df30 _ZN4KindIN3per7SpeciesILi1EEE5EnemyE3isAERK4Type
// family 0x0019230 _ZN3per6typeOfILi5EEERK4Typev
// family 0x0011830 _ZNK12TypeWithBaseIN3per1AENS0_1BEE6equalsERK4Type
// family 0x0051fb0 _ZN3per12StateMachine6updateEv
// family 0x096bff0 _ZNK4KindIN3per4PropILi5EEE7SceneryE8isKindOfERK4Type
// family 0x000c800 _ZN8VillagerD0Ev
// family 0x007b870 _ZNK12TypeWithBaseIN3per1BENS0_5ThingILi5EEEE6equalsERK4Type
// family 0x0052a30 _ZN3per12StateMachine6changeEh
// family 0x09930d0 _ZNK4KindIN3per4PropILi1EEE7SceneryE8isKindOfERK4Type
// family 0x0033dc0 _ZNSt3__110__function6__funcIZN10ObjectList3addIN3per5ThingILi1EEEEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISC_EEF6JobPtrvEEclEv
// family 0x0046000 _ZN3per12SharedHolderD2Ev
// family 0x0046060 _ZN3per12SharedHolderD0Ev
// family 0x0181bb0 _ZNK4KindIN3per8PurebredILi2EEENS0_5BreedILi2EEEE8isKindOfERK4Type
// family 0x001e480 _ZN3per5ThingILi2EE10enterListsEv
// family 0x0021600 _ZNSt3__120__shared_ptr_pointerIPN3per5OwnedILi1EEENS_14default_deleteIS3_EENS_9allocatorIS3_EEE16__on_zero_sharedEv
// family 0x0036680 _ZNSt3__120__shared_ptr_emplaceIN3per5LargeENS_9allocatorIS2_EEED0Ev
// family 0x0017f80 _ZNSt3__120__shared_ptr_emplaceIN3per9SmallBodyENS_9allocatorIS2_EEED0Ev
// family 0x00365f0 _ZNSt3__120__shared_ptr_emplaceIN3per5LargeENS_9allocatorIS2_EEED2Ev
// family 0x0017f50 _ZNSt3__120__shared_ptr_emplaceIN3per9SmallBodyENS_9allocatorIS2_EEED2Ev
// family 0x0034c30 _ZN3per5LargeD0Ev
// family 0x0090b80 _ZNK4KindIN3per8ResidentILi2EEE8VillagerE8isKindOfERK4Type
// family 0x0031b50 _ZN3per5LargeD2Ev
// family 0x017a260 _ZN4KindI8Villager7SpeakerE3isAERK4Type
// family 0x00b2600 _ZNSt3__120__shared_ptr_emplaceIN3per5LargeENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x00118c0 _ZNK4Type6equalsERKS_
// family 0x00320a0 _ZN10ObjectList3addIN3per5ThingILi5EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x0039350 _ZN3per5ThingILi7EE10enterListsEv
