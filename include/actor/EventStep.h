// The end of a boss event: the functions kept under its name are called, then the event itself is played. Names are guesses.
// For callback_find.cpp and callback_find_one.cpp. The game has two versions of playNamed; the names and attributes come from the two files.
#pragma once
#include "actor/std.h"
#include "actor/Callbacks.h"

namespace per { struct Event; }
// Kept as a function in the game (0x0159e50, matched in lib/captures.cpp).
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Event>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
}}

namespace per {
typedef std::function<void()> Callback;
struct Event {                                   // see Event.h; here the lists hold functions without an argument, as they are called that way
    PLAY_ATTRIBUTE void PLAY_NAMED(const Name& name, int mode);
    bool isInPlayerGroup() const;                // 0x015d730
    bool play(const Name& name, const Callback& onEnd, int mode);                   // 0x015d860
    INL void playCopy(const Name& name, Callback onEnd, int mode) { play(name, onEnd, mode); }      // guess, as addTo in enemy_callbacks.cpp
    bool isActorAlive() const;                   // 0x015e2a0
    void setOnDead(Callback f);                  // 0x015d230, matched in lib/linked.cpp
    void addOnEnd(const Name& name, Callback f);  // 0x015d480, matched in enemy_callbacks.cpp

    char _0[0x50];
    Callback mOnDead;                            // 0x50
    CallbackList<Callback> mOnStart;             // 0x80
    CallbackList<Callback> mOnEnd;               // 0x98
    char _b0[0xb0];
    bool mIsStarted;                             // 0x160
};

__attribute__((noinline)) static Callback find(const CallbackList<Callback>& list, const Name& name) {
    for (const auto& i : list.mItems)
        if (isSame(name, i.first.c_str())) return i.second;
    return nullptr;
}

void Event::PLAY_NAMED(const Name& name, int mode) {
    if (!isInPlayerGroup()) return;
    if (Callback onStart = find(mOnStart, name)) onStart();
    Callback onEnd = find(mOnEnd, name);
    playCopy(name, onEnd, mode);
}

// Waits for an event: starts it under its own name and keeps what was to happen at its end behind its own functions.
struct EVENT_STEP {
    __attribute__((used)) void begin();          // called through a thunk, so it is the function of a second base class
    char _0[0x10];
    char mName[32];                              // 0x10: a text with a fixed capacity
    size_t mNameLength;                          // 0x30
    bool _38;
    bool mIsOver;                                // 0x39
    std::weak_ptr<Event> mEvent;                 // 0x40
    Name name() const { return Name(mName, mNameLength); }
};
struct AfterDeath { EVENT_STEP* mStep; Callback mBefore; void operator()() const; };        // lambdas in the game
struct AfterEnd { EVENT_STEP* mStep; Callback mBefore; void operator()() const; };

void EVENT_STEP::begin() {
    std::shared_ptr<Event> event = mEvent.lock();
    if (!event) return;
    {
        Callback before = event->mOnDead;
        event->setOnDead(AfterDeath{this, before});
    }
    {
        Callback before = find(event->mOnEnd, name());
        event->addOnEnd(name(), AfterEnd{this, before});
    }
    mIsOver = false;
    event->mIsStarted = false;
    event->PLAY_NAMED(name(), 3);
}
}
