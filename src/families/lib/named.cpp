// build: lto types.cpp
// Small pieces with a name or a weak reference in them. Names are guesses.
#include "lib/actor.h"
#include <stdexcept>
#include <string.h>

#define KEEP __attribute__((used))

namespace per {
// A text of up to 31 characters, stored in place.
struct ShortText {
    char mText[0x20];
    size_t mLength;                              // 0x20
    void assign(const char* text, size_t length) {
        if (length >= sizeof(mText)) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, text, length);
        mText[mLength] = '\0';
    }
};
struct EventName {
    ShortText mName;
    bool mFlag;                                  // 0x28
};
// An event that somebody wants to be told about (0x1676e0: "AlbatossEnd").
template <int N> struct Expected {
    char _0[0x10];
    EventName mEvent;                            // 0x10
    std::weak_ptr<Actor> mOwner;                 // 0x40
    void set(const EventName& event, std::weak_ptr<Actor> owner) {
        mOwner = owner;
        mEvent.mName.assign(event.mName.mText, event.mName.mLength);
        mEvent.mFlag = event.mFlag;
    }
};
template <int N> KEEP void expect(Expected<N>& e, const EventName& event, const std::weak_ptr<Actor>& owner) { e.set(event, owner); }
template void expect<1>(Expected<1>&, const EventName&, const std::weak_ptr<Actor>&);

// The object behind a weak pointer as class T, or nothing.
template <int N> struct Owned : Kind<Owned<N>, Actor> {};
template <int N> struct Part {
    char _0[0x48];
    std::weak_ptr<Object> mOwner;                // 0x48
    std::shared_ptr<Owned<N>> getOwner() const { return dynamicPointerCast<Owned<N>>(mOwner.lock()); }
};
// Called more than once, so that it stays a function of its own.
template <int N> KEEP bool haveOwners(const Part<N>& p, const Part<N>& q) { return p.getOwner() && q.getOwner(); }
template bool haveOwners<1>(const Part<1>&, const Part<1>&);

// The type check of a class with three base classes, where all four type objects are set up in place (0xaa150). In most copies the
// base classes are Entity, Drawn and Placed (actor.h), in some others.
template <int N> struct First : Object { static bool isA(const Type& t) { return &t == &TypeOf<First>::get(); } };
template <int N> struct Second : Kind<Second<N>, First<N>> {};
template <int N> struct Third : Kind<Third<N>, Second<N>> {};
template <int N> struct Being : Kind<Being<N>, Third<N>> {};
template <int N> KEEP void makeBeing(void* p) { new (p) Being<N>; }
template void makeBeing<1>(void*);
template void makeBeing<2>(void*);                               // 0x458d0: seldom one of the base classes
}

// Matched against the game (one address of each family):
// family 0x08c7cf0 _ZNK3per4PartILi1EE8getOwnerEv
// family 0x00aa150 _ZNK4KindIN3per5BeingILi1EEENS0_5ThirdILi1EEEE8isKindOfERK4Type
// family 0x0169870 _ZN3per6expectILi1EEEvRNS_8ExpectedIXT_EEERKNS_9EventNameERKNSt3__18weak_ptrI5ActorEE
// family 0x00458d0 _ZNK4KindIN3per5BeingILi2EEENS0_5ThirdILi2EEEE8isKindOfERK4Type
