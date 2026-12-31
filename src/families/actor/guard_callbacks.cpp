// What an enemy does when it guards (listenGuarded in actor/EnemyParts.h). Names are guesses.
// build: lto ../lib/types.cpp
#include "lib/actor.h"
#include "lib/states.h"

#ifndef KEEP
#define KEEP __attribute__((used))
#endif

struct HitInfo; struct HitSource;

namespace per {
template <int N> struct Guarding : Object { void guarded(const HitInfo& info, const HitSource& source, int how); };
template <int N> struct Guard {                                         // a lambda in the game
    std::weak_ptr<Guarding<N>> mSelf;
    KEEP void operator()(const HitInfo& info, const HitSource& source) const {
        if (auto self = mSelf.lock()) self->guarded(info, source, 0);
    }
};
template <int N> struct CarefulGuard {
    std::weak_ptr<Guarding<N>> mSelf;
    KEEP void operator()(const HitInfo& info, const HitSource& source) const {
        auto self = mSelf.lock();
        if (!isAlive(self)) return;
        self->guarded(info, source, 0);
    }
};
// Asks the same enemy something, no if it is gone.
template <int N> struct Asked : Object { bool answer(const HitInfo& info); };
template <int N> struct Question {
    std::weak_ptr<Asked<N>> mSelf;
    KEEP bool operator()(const HitInfo& info) const {
        auto self = mSelf.lock();
        if (!isAlive(self)) return false;
        return self->answer(info);
    }
};
template struct Question<4>;
// The callback for a hit, inlined into the std::function's caller.
template <int N> struct Struck : Object { void struck(const unsigned short& kind, const HitInfo& info, const HitSource& source); };
template <int N> struct StruckCallback {
    std::weak_ptr<Struck<N>> mSelf;
    void operator()(unsigned short kind, const HitInfo& info, const HitSource& source) const {
        auto self = mSelf.lock();
        if (!isAlive(self)) return;
        self->struck(kind, info, source);
    }
};
KEEP void setCallback(std::function<void(unsigned short, const HitInfo&, const HitSource&)>& f, const StruckCallback<5>& c) { f = c; }
template struct Guard<1>;
template struct CarefulGuard<2>;
}
// family 0x023a760 _ZNK3per5GuardILi1EEclERK7HitInfoRK9HitSource
// family 0x0254190 _ZNK3per12CarefulGuardILi2EEclERK7HitInfoRK9HitSource
// family 0x0248b20 _ZNK3per8QuestionILi4EEclERK7HitInfo
// family 0x0254950 _ZNSt3__110__function6__funcIN3per14StruckCallbackILi5EEENS_9allocatorIS4_EEFvtRK7HitInfoRK9HitSourceEEclEOtS9_SC_
