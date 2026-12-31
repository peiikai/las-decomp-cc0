// The parts of a boss that hurt and that are hurt, made by a function of the boss. The header of the enemies (EnemySetUp.h) does it all;
// here only what a boss has as functions of its own. `#define ENEMY name` first, as there. Names are guesses.
#pragma once
#include "actor/EnemySetUp.h"
namespace per { namespace ENEMY { struct Self : EnemyBase { static const Type& type() { return TypeOf<Self>::get(); }
    typedef const std::weak_ptr<Self>& Me;
    std::shared_ptr<Walk> mWalk;                                    // 0x0ff0
    std::shared_ptr<Model> mModel;                                  // 0x1000
    void setUpAttack(Me self) noexcept; void setUpDamage(Me self) noexcept;
}; } }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::ENEMY::Self>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // a copy for each boss
}}
template <> __attribute__((noinline)) std::shared_ptr<per::ENEMY::Self> sharedFrom(const std::weak_ptr<Object>& p) { return dynamicPointerCast<per::ENEMY::Self>(std::shared_ptr<Object>(p)); }
#define PART(T, OFFSET) at<std::shared_ptr<T>>(this, OFFSET)
