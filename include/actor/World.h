// A world of named objects and the factory that creates one class of them. Names are guesses; offsets from the game.
// The file that includes this defines per::make<T>, which builds the object.
#pragma once
#include "actor/Factory.h"
#include "actor/std.h"

using Table = std::unordered_map<Name, std::shared_ptr<Object>, NameHash, NameEqual>;      // find: 0x0fb3540

struct World {
    char _0[0x10];
    Table mObjects;                     // 0x10
    Table mReserved;                    // 0x38
    Table mLeaving;                     // 0x60

    bool add(const std::shared_ptr<Object>&);           // 0x0fb3360
    bool isFree(const Name& name) const {
        if (mObjects.find(name) != mObjects.end()) return mLeaving.find(name) != mLeaving.end();
        return mReserved.find(name) == mReserved.end();
    }
};

#if defined(CREATE_INLINE) || defined(CREATE_APART)
void enterUpdate(const std::shared_ptr<Object>& o);
#else
__attribute__((noinline)) void enterUpdate(const std::shared_ptr<Object>& o) { enter(ObjectManager::instance(), o); }       // 0x0fab540
#endif

namespace per {
struct Param;
struct Class;
struct Settings { char _0[0x1c0]; Settings(const Param*) noexcept; ~Settings(); };
struct CreateArg { NodeArg<World> node; Settings settings; };
struct Middle : Object {};
struct Class : Middle { Class(const CreateArg&); };
template <int N> struct Made : Middle { Made(const CreateArg&); };    // more classes: their factories had other profile counts
struct NameOwner;
struct Named { std::shared_ptr<NameOwner> o; Name name; };                 // the name lives as long as its owner
__attribute__((noinline)) inline Named nameOf(const Param* param) { return *(const Named*)param; }            // 0x0023830, body unknown
template <class T> std::shared_ptr<T> make(const Param* param, const NodeArg<World>& node);
template <class T, class... A> std::shared_ptr<T> makeWith(const Param* param, const NodeArg<World>& node, A&&... more);
}

// Takes a base class between Object and the class that is made: its copies have counts of their own.
inline bool isMadeAlive(std::shared_ptr<per::Middle> p) { return p && !(p->mFlags & Object::cDead); }

template <class T> struct Factory {
    int mCount = 0;
    static std::unique_ptr<Factory, void (*)(Factory*)> sInstance;          // 0x1cc6d88
    static void destroyInstance(Factory* f) { delete f; }                   // 0x0030bc0
    static Factory& instance() {
        if (!sInstance) sInstance = {new Factory, destroyInstance};
        return *sInstance;
    }

    // 0x0030bd0
#ifndef CREATE_INLINE
    __attribute__((noinline))
#endif
    std::shared_ptr<T> create(const per::Param* const& param, const std::shared_ptr<World>& world, const Name& name) {
        if (!name.isValid()) return {};
        if (!world->isFree(name)) return {};
        NodeArg<World> arg(name, world);
        std::shared_ptr<T> obj = per::make<T>(param, arg);
        if (!isMadeAlive(obj)) return {};
        setUp(obj.get());
        if (!isMadeAlive(obj)) return {};
        enterUpdate(obj);
        mCount++;
        if (!world->add(obj)) {
            destroy(obj.get());
            return {};
        }
        return obj;
    }

    // 0x0894830: the same with more arguments for the constructor (items).
#ifndef CREATE_INLINE
    template <class... A> __attribute__((noinline))
#else
    template <class... A>
#endif
    std::shared_ptr<T> createWith(const per::Param* const& param, const std::shared_ptr<World>& world, const Name& name, A&&... more) {
        if (!name.isValid()) return {};
        if (!world->isFree(name)) return {};
        NodeArg<World> arg(name, world);
        std::shared_ptr<T> obj = per::makeWith<T>(param, arg, more...);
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
template <class T> std::unique_ptr<Factory<T>, void (*)(Factory<T>*)> Factory<T>::sInstance{nullptr, nullptr};
