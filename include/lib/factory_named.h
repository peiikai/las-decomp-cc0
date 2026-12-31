// Factory for a class whose constructor also gets the name of the class (0x0a009d0 and others). Names are guesses.
#pragma once
#include "actor/World.h"

#ifndef MAKE_APART
#define MAKE_APART __attribute__((noinline))
#endif

namespace per {
struct View { const char* mData; size_t mLength; View(const char* s) : mData(s), mLength(__builtin_strlen(s)) {} };
struct PlacedArg {                              // what World.h calls CreateArg
    NodeArg<World> mNode;                       // 0x000
    alignas(16) Settings mSettings;             // 0x030
    ~PlacedArg();                               // 0x00319f0
};
struct alignas(16) Npc : Middle {
    Npc(const PlacedArg& arg, __attribute__((noescape)) const View& className);       // 0x09fee10; it does not keep the address (see items.cpp)
    Npc(const PlacedArg& arg, const char* className) : Npc(arg, View(className)) {}
    virtual ~Npc();
    char _48[0x2e0 - 0x48];
};
template <class T, class... A> MAKE_APART std::shared_ptr<T> makeWith(const Param* param, const NodeArg<World>& node, A&&... more) {     // 0x0a00fd0
    PlacedArg arg{node, Settings(param)};
    return std::make_shared<T>(arg, more...);
}
}
