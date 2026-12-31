// The one factory of the game, for classes whose constructor gets more than the usual arguments: items, characters, cameras.
// The factory is one object (0x1cc6d88) with a create() for each class and list of arguments. Names are guesses; offsets from the game.
#pragma once
#include "actor/World.h"

// BUILD_INLINE: for the classes whose create() has the two functions inlined; they ran in the profiling session.
#ifdef BUILD_INLINE
#define BUILDER
#else
#define BUILDER __attribute__((noinline))
#endif

namespace per {
struct View { const char* mData; size_t mLength; View(const char* s) : mData(s), mLength(__builtin_strlen(s)) {} };
struct PlacedArg {                               // what World.h calls CreateArg
    NodeArg<World> mNode;                        // 0x000
    alignas(16) Settings mSettings;              // 0x030
    ~PlacedArg();                                // 0x00319f0
};
template <class T, class... A> BUILDER std::shared_ptr<T> buildShared(const PlacedArg& arg, const A&... more) { return std::make_shared<T>(arg, more...); }
template <class T, class... A> BUILDER std::shared_ptr<T> build(const Param* param, const NodeArg<World>& node, const A&... more) {
    PlacedArg arg{node, Settings(param)};
    return buildShared<T>(arg, more...);
}
}

struct ThingFactory {
    int mCount = 0;
    static std::unique_ptr<ThingFactory, void (*)(ThingFactory*)> sInstance;        // 0x1cc6d88
    static void destroyInstance(ThingFactory* f);                                   // 0x0030bc0
    static ThingFactory& instance() {
        if (!sInstance) sInstance = {new ThingFactory, destroyInstance};
        return *sInstance;
    }

#ifndef CREATE_INLINE
    template <class T, class... A> __attribute__((noinline))
#else
    template <class T, class... A>
#endif
    std::shared_ptr<T> create(const per::Param* const& param, const std::shared_ptr<World>& world, const Name& name, const A&... more) {
        // The game's code has the empty answer before the second test, as `goto` gives it. The real source may be a macro.
        if (name.isValid()) goto valid;
no:     return {};
valid:
        if (!world->isFree(name)) goto no;
        NodeArg<World> arg(name, world);
        std::shared_ptr<T> obj = per::build<T>(param, arg, more...);
        if (!isAlive(obj)) return {};
        setUp(obj.get());
        if (!isAlive(obj)) return {};
        enterUpdate(obj);
        mCount++;
        if (!world->add(obj)) {
            destroy(obj.get());
            return {};
        }
        return obj;
    }
};
