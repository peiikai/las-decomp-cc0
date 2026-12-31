// The search for the player (or another actor) as the enemy classes do it. Names are guesses; layout in lib/actor.h.
#pragma once
#include "lib/actor.h"
#include "lib/states.h"

struct AnyActor { bool operator()(const std::shared_ptr<Actor>&) const { return true; } };

std::shared_ptr<Object> findObject(const Object& from, std::function<bool(const std::shared_ptr<Object>&)> filter);    // 0x0fa99f0

// First object that is an Actor and passes the filter (0x00296f0).
__attribute__((noinline)) inline std::shared_ptr<Actor> findActor(const Object& from, std::function<bool(const std::shared_ptr<Actor>&)> filter) {
    return dynamicPointerCast<Actor>(findObject(from, [filter](const std::shared_ptr<Object>& o) {
        auto a = dynamicPointerCast<Actor>(o);
        return a && filter(a);
    }));
}
// The same with a filter that wants another class; there is no check that the actor is a T.
template <class T>
__attribute__((noinline)) std::shared_ptr<T> findAs(const Object& from, std::function<bool(const std::shared_ptr<T>&)> filter) {
    return std::static_pointer_cast<T>(findActor(from, [filter](const std::shared_ptr<Actor>& a) { return filter(std::static_pointer_cast<T>(a)); }));
}
inline std::shared_ptr<Actor> findPlayer(const Object& from) { return findActor(from, AnyActor()); }
