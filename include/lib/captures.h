#pragma once
// What the game's lambdas capture. Every lambda is a class of its own, and the compiler writes the same eight
// std::function members for each, so the captures below stand for all lambdas with the same contents.
#include <functional>
#include <memory>
#include <string>
#include <vector>

#define KEEP __attribute__((used))      // seen from outside the file: not made internal by the LTO link

namespace per {
struct Class { virtual ~Class(); };     // some game class
template <int N> struct Type : Class {};
template <int N> struct Arg { int a; };  // an argument type, so that std::function has counts of its own
void body(const void* captures);
template <class C> KEEP std::function<void()> make(const C& c) { return c; }
}
#define CAPTURES(name, ...) struct name { __VA_ARGS__ void operator()() const { body(this); } }; template std::function<void()> make(const name&);
