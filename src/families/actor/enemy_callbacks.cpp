// Adds a function for the start and one for the end of a boss event, both under the same name. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Event.h"

namespace per {
typedef std::function<void(Event*)> OnEvent;
struct EventLists {                              // the lists of an Event
    char _0[0x80];
    CallbackList<OnEvent> mOnStart;              // 0x080
    CallbackList<OnEvent> mOnEnd;                // 0x098

    void add(const Name& name, const OnEvent& onStart, const OnEvent& onEnd);
    void addOnEnd(const Name& name, const OnEvent& f);
};
// The list's function takes a reference; the copies come from a helper that takes the function by value (guess).
INL void addTo(CallbackList<OnEvent>& list, const Name& name, OnEvent f) { list.set(name, f); }

// family 0x015d480 _ZN3per10EventLists8addOnEndERK4NameRKNSt3__18functionIFvPNS_5EventEEEE
__attribute__((used)) void EventLists::addOnEnd(const Name& name, const OnEvent& f) { addTo(mOnEnd, name, f); }

// family 0x016ac70 _ZN3per10EventLists3addERK4NameRKNSt3__18functionIFvPNS_5EventEEEESB_
__attribute__((used)) void EventLists::add(const Name& name, const OnEvent& onStart, const OnEvent& onEnd) {
    addTo(mOnStart, name, onStart);
    addTo(mOnEnd, name, onEnd);
}
}
