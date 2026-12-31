// The functions that set an object of the field up: they add its components and go on when the last of them has loaded.
// Every class of the game has its own copy of all the small functions, so everything here has a number. Names are guesses.
// Include "actor/std.h" first, then this, and name the pointers whose destructor stayed a function with KEPT_POINTER.
#pragma once
#include "ui/After.h"
#include "actor/Event.h"
#include "actor/Factory.h"
#include "ui/Steps.h"

namespace field {
template <int N> struct Told : Object {};                            // stands for the class of the pointer that a function object keeps
template <int N> struct Init : Told<N> {};                           // the same as `DeferredInit`
template <int N> void addInto(NOESCAPE std::shared_ptr<Init<N>>* out, Node* parent, const Name& name);
template <int N> MAKER std::shared_ptr<Init<N>> addDeferredInit(Node* parent, const Name& name) { std::shared_ptr<Init<N>> made; addInto(&made, parent, name); return made; }   // 0x003b920, body not written here

struct Option { union { float mFloat; int mValue; }; unsigned char mKind; bool isNumber() const { return mKind == 3; } };       // one of the values the map gives an object
struct Field : Node {                                               // what all these objects have
    char _88[0xa0 - 0x88];
    unsigned short mKind;                                           // 0xa0
    char _a2[0xb0 - 0xa2];
    int mNumber;                                                    // 0xb0, guess
    char _b4[0xbc - 0xb4];
    Option mOptions[8];                                             // 0xbc
    char _fc[0x250 - 0xfc];
    struct Done* mDone;                                             // 0x250, guess: what is remembered in the save data
    char _258[0x2a8 - 0x258];
};

template <int N> struct Loaded {};
template <int N> struct PartBase : Node {
    char _88[0x1d8 - 0x88];
    std::shared_ptr<typename After<Loaded<N>>::Ending> mLoading;    // 0x1d8, guess: ends when everything is loaded
};
template <int N> struct Part : PartBase<N> {};
template <int N> struct Self : Field {};
template <class T> T* newPart(Node* parent, const Name& name);
template <class T> MAKER std::shared_ptr<T> addPart(Node* parent, const Name& name) { return std::shared_ptr<T>(newPart<T>(parent, name)); }        // one copy per class, src/families/component/add.cpp
template <class T> MAKER std::shared_ptr<T> selfOf(const std::weak_ptr<Object>& p) { return sharedFrom<T>(p); }                                     // one copy per class, src/families/lib/actor_small.cpp
template <int N> inline void afterLoading(const std::shared_ptr<typename After<Loaded<N>>::Ending>& loading, typename After<Loaded<N>>::Next f) { After<Loaded<N>>::end(loading, f); }

template <int N> struct Ready { std::shared_ptr<Init<N>> mInit; void operator()(Loaded<N>) const; };                                      // guess: tells the init object that the loading is done
template <int N> struct Begin { std::shared_ptr<Self<N>> mSelf; std::shared_ptr<Init<N>> mInit; void operator()(Loaded<N>) const; };      // the object does something first

template <int N> struct Start { std::shared_ptr<Self<N>> mSelf; std::shared_ptr<Told<N>> mInit; void operator()(Loaded<N>) const; };      // the same as Begin, its second pointer with run counts of its own

template <class T, class A> T* newPart(Node* parent, const Name& name, const A& a);
template <class T, class A> MAKER std::shared_ptr<T> addPart(Node* parent, const Name& name, const A& a) { return std::shared_ptr<T>(newPart<T>(parent, name, a)); }
bool isDone(struct Done* what, void* p) noexcept;                   // 0x0023490
}
#define KEPT_POINTER(...) namespace std { inline namespace __1 { template <> __attribute__((noinline)) inline shared_ptr<__VA_ARGS__>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } } }
