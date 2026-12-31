// build: lto manager.cpp base_object.cpp watch_base.cpp types.cpp
// Making step watchers (lib/watch.h). Every caller has an enum of its own for the kind, so there is one function for each: four with a word and four with a byte.
// The function returns the pointer as a value; the link makes it internal, and then the place for the result comes in x0 instead of x8. Names are guesses.
#include "lib/watch.h"
#include "lib/create.h"

#define KEEP __attribute__((used))

// The same as create, for an argument that is handed on.
template <class T, class A> std::shared_ptr<T> createFrom(const Behavior::Place& place, A&& argument) { return std::shared_ptr<T>(new T(place, std::move(argument))); }

StepWatch::~StepWatch() {}

enum WordKind : int; enum ByteKind : unsigned char;
// Two callers, so that the functions stay functions.
template <int N> KEEP void makeWatches(std::shared_ptr<StepWatch>* made, const Behavior::Place& place, const std::shared_ptr<WatchedNode>& node, const WordKind& a, const ByteKind& b) {
    new (made) std::shared_ptr<StepWatch>(create<StepWatch>(place, node, a));
    new (made + 1) std::shared_ptr<StepWatch>(create<StepWatch>(place, node, b));
    new (made + 2) std::shared_ptr<StepWatch>(create<StepWatch>(place, node));
}
// A caller that has a node of a more special kind.
struct WatchedNode { int _0; };
struct SpecialNode : WatchedNode {};
enum OtherKind : int;
template <int N> KEEP void makeOtherWatches(std::shared_ptr<StepWatch>* made, std::shared_ptr<NodeWatch>* plain, const Behavior::Place& place, const std::shared_ptr<SpecialNode>& node, const OtherKind& a, const std::shared_ptr<WatchedNode>& any, std::shared_ptr<WatchedNode>& given) {
    new (made) std::shared_ptr<StepWatch>(create<StepWatch>(place, node, a));
    new (plain) std::shared_ptr<NodeWatch>(create<NodeWatch>(place, any));
    new (plain + 1) std::shared_ptr<NodeWatch>(createFrom<NodeWatch>(place, std::move(given)));
}
template void makeOtherWatches<0>(std::shared_ptr<StepWatch>*, std::shared_ptr<NodeWatch>*, const Behavior::Place&, const std::shared_ptr<SpecialNode>&, const OtherKind&, const std::shared_ptr<WatchedNode>&, std::shared_ptr<WatchedNode>&);
template void makeOtherWatches<1>(std::shared_ptr<StepWatch>*, std::shared_ptr<NodeWatch>*, const Behavior::Place&, const std::shared_ptr<SpecialNode>&, const OtherKind&, const std::shared_ptr<WatchedNode>&, std::shared_ptr<WatchedNode>&);
template void makeWatches<0>(std::shared_ptr<StepWatch>*, const Behavior::Place&, const std::shared_ptr<WatchedNode>&, const WordKind&, const ByteKind&);
template void makeWatches<1>(std::shared_ptr<StepWatch>*, const Behavior::Place&, const std::shared_ptr<WatchedNode>&, const WordKind&, const ByteKind&);

// A behavior that is fitted to an object of a chosen kind (vtable 0x1b5bb50); its functions sit next to those of the step watchers and get the same enums.
namespace per {
template <int N> struct Part;
struct Subject : Object {};                                  // what it is fitted to
template <class T, class U> std::shared_ptr<T> castTo(const std::shared_ptr<U>& p) {      // dynamicPointerCast of lib/actor.h, from any type
    U* o = p.get();
    const Type& type = TypeOf<T>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<T>(p, static_cast<T*>(static_cast<Object*>(o)));
    return std::shared_ptr<T>();
}
struct Chosen : Object {};                                   // type object 0x1cab3d8, derives from another class
struct Fitting : Behavior {
    Fitting(const Place& place, std::shared_ptr<Subject> object, int kind = 1, unsigned char state = 0) : Behavior(place), mObject(object), mKind(kind), mState(state) {        // 0xe5f60
        if (mKind >= 1) mChosen = castTo<Chosen>(mObject);
    }
    ~Fitting() override;                                     // 0xe6430
    std::shared_ptr<Part<0>> m58;
    std::shared_ptr<Part<1>> m68;
    std::shared_ptr<Subject> mObject;                         // 0x78
    std::shared_ptr<Chosen> mChosen;                          // 0x88: the same object, only for a kind above 0
    std::shared_ptr<Part<2>> m98;
    std::shared_ptr<Part<3>> ma8;
    std::shared_ptr<Part<4>> mb8;
    int mKind;                                               // 0xc8
    unsigned char mState;                                             // 0xcc
    std::shared_ptr<Part<5>> md0;
};
KEEP Fitting::~Fitting() {}

// Two callers, so that the functions stay functions.
template <int N> KEEP void makeFittings(std::shared_ptr<Fitting>* made, const Behavior::Place& place, const std::shared_ptr<Subject>& object, const WordKind& a, const ByteKind& b) {
    new (made) std::shared_ptr<Fitting>(create<Fitting>(place, object, a));
    new (made + 1) std::shared_ptr<Fitting>(create<Fitting>(place, object, b));
    new (made + 2) std::shared_ptr<Fitting>(create<Fitting>(place, object));
    new (made + 3) std::shared_ptr<Fitting>(create<Fitting>(place, object, a, b));       // the game has one caller that gives a state
}
template void makeFittings<0>(std::shared_ptr<Fitting>*, const Behavior::Place&, const std::shared_ptr<Subject>&, const WordKind&, const ByteKind&);
template void makeFittings<1>(std::shared_ptr<Fitting>*, const Behavior::Place&, const std::shared_ptr<Subject>&, const WordKind&, const ByteKind&);
}

// Matched against the game (one address of each family):
// family 0x01c29a0 _Z6createIN3per7FittingEJN8Behavior5PlaceENSt3__110shared_ptrINS0_7SubjectEEE8WordKindEENS5_IT_EEDpRKT0_
// family 0x0460850 _Z6createIN3per7FittingEJN8Behavior5PlaceENSt3__110shared_ptrINS0_7SubjectEEE8ByteKindEENS5_IT_EEDpRKT0_
// family 0x06ec150 _Z6createIN3per7FittingEJN8Behavior5PlaceENSt3__110shared_ptrINS0_7SubjectEEEEENS5_IT_EEDpRKT0_
// family 0x00e5f60 _ZN3per7FittingC2ERKN8Behavior5PlaceENSt3__110shared_ptrINS_7SubjectEEEih
// family 0x00e6430 _ZN3per7FittingD2Ev
// family 0x10545d0 _ZN9StepWatchD2Ev
// family 0x10547b0 _ZN9StepWatchD0Ev
// family 0x01c2f40 _Z6createI9StepWatchJN8Behavior5PlaceENSt3__110shared_ptrI11WatchedNodeEE8WordKindEENS4_IT_EEDpRKT0_
// family 0x0460df0 _Z6createI9StepWatchJN8Behavior5PlaceENSt3__110shared_ptrI11WatchedNodeEE8ByteKindEENS4_IT_EEDpRKT0_
// family 0x06ec6e0 _Z6createI9StepWatchJN8Behavior5PlaceENSt3__110shared_ptrI11WatchedNodeEEEENS4_IT_EEDpRKT0_
// family 0x0bf50b0 _Z6createI9NodeWatchJN8Behavior5PlaceENSt3__110shared_ptrI11WatchedNodeEEEENS4_IT_EEDpRKT0_
// family 0x0886100 _Z10createFromI9NodeWatchNSt3__110shared_ptrI11WatchedNodeEEENS2_IT_EERKN8Behavior5PlaceEOT0_
// family 0x0d60a70 _Z6createIN3per7FittingEJN8Behavior5PlaceENSt3__110shared_ptrINS0_7SubjectEEE8WordKind8ByteKindEENS5_IT_EEDpRKT0_
// family 0x0ba4960 _Z6createI9StepWatchJN8Behavior5PlaceENSt3__110shared_ptrI11SpecialNodeEE9OtherKindEENS4_IT_EEDpRKT0_
