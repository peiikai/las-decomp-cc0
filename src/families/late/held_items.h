// Characters that hold up an item: they create its model below themselves and go on when it is loaded (the simple ones are in
// mid/item_models.cpp). Every class of the game has its own copy of the small functions, so everything has a number. Names are guesses.
#pragma once
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))
#define KEPT(...) namespace std { inline namespace __1 { template <> __attribute__((noinline)) inline shared_ptr<__VA_ARGS__>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } } }

namespace held {
template <int N> struct Tag {};
template <int N> struct Place : Object {};                          // guess: what the model hangs below
template <int N> struct Owner : Place<N> {};
template <int N> struct Holder;
template <int N> struct Resources {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> using End = typename After<Tag<N>>::Ending;
template <int N> struct Model : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending {};
template <int N> std::shared_ptr<Model<N>> newModel();
template <int N> void addModel(std::shared_ptr<Model<N>>* out, const std::shared_ptr<Place<N>>& parent, const Name& name, const Resources<N>* resources, int item);
template <int N> MAKER std::shared_ptr<Model<N>> makeModel(const std::shared_ptr<Place<N>>& parent, const Name& name, const std::shared_ptr<const Resources<N>>& resources, int item) {     // 0x8d3670, body not written here
    std::shared_ptr<Model<N>> made = newModel<N>();
    addModel<N>(&made, parent, name, resources.get(), item);
    return made;
}
template <class T> MAKER std::shared_ptr<T> selfOf(const std::weak_ptr<Object>& p) { return sharedFrom<T>(p); }
template <class T> MAKER std::shared_ptr<T> ownerOf(const Node* node) { return sharedFrom<T>(node->mParent); }
template <int N> struct Ready { std::shared_ptr<Holder<N>> mSelf; int mSlot; void operator()(Tag<N>) const; };
template <int N> struct ReadyOne { std::shared_ptr<Holder<N>> mSelf; void operator()(Tag<N>) const; };
}
