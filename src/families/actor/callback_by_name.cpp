// build: lto
// level: O3
// Gives out one of an object's own functions by its name, for event scripts. The class names are guesses; the function names
// are the game's.
#include "lib/captures.h"
#include "actor/std.h"
#include "actor/Callbacks.h"

namespace per {
template <int N> struct OnlyShared { std::shared_ptr<Type<N>> a; void operator()(Arg<301>) const { body(this); } };
template <int N> __attribute__((nothrow)) std::function<void(Arg<301>)>& store(std::function<void(Arg<301>)>& f, OnlyShared<N>&& c);     // lib/captures2.cpp

// isSame of Callbacks.h with run counts of its own.
INL bool isCalled(const Name& a, const char* text) {
    const char *p = a.data(), *q = text;
    if (!p) return !q;
    if (!q) return false;
    if (a.size() != strlen(q)) return false;
    for (const char* end = q + a.size(); q < end;)
        if (*p++ != *q++) return false;
    return true;
}

typedef std::function<void(Arg<301>)> Script;
struct NamedFunctions {                          // a lambda in the game: it keeps the object that the functions belong to
    std::shared_ptr<Type<301>> mObject;
#define ONE(NAME) KEEP bool find##NAME(Script& out, const Name& name) const { \
        if (isCalled(name, #NAME)) { store(out, OnlyShared<301>{mObject}); return true; } \
        return false; \
    }
#define TWO(FIRST, SECOND) KEEP bool find##FIRST##Or##SECOND(Script& out, const Name& name) const { \
        if (isCalled(name, #FIRST)) { store(out, OnlyShared<301>{mObject}); return true; } \
        if (isCalled(name, #SECOND)) { store(out, OnlyShared<301>{mObject}); return true; } \
        return false; \
    }
    ONE(WaitCatch)
    ONE(SetItemVisibility)
    ONE(DoorOpen)
    ONE(CloseGate)
    ONE(CheckStatus)
    TWO(SetItemVisibility, ChangeIdleAnimation)
    TWO(SetPineappleStatus, ChangeIdleAnimation)
    TWO(PutMermaidScale, SlideMove)
    TWO(ShowNextInstrument, PlayInstrumentTailorChannel)
};
}
// family 0x0a15bd0 _ZNK3per14NamedFunctions13findWaitCatchERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x0a46b30 _ZNK3per14NamedFunctions21findSetItemVisibilityERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x0a6c1e0 _ZNK3per14NamedFunctions12findDoorOpenERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x0c43270 _ZNK3per14NamedFunctions13findCloseGateERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x0c6f100 _ZNK3per14NamedFunctions15findCheckStatusERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x09c8850 _ZNK3per14NamedFunctions42findSetItemVisibilityOrChangeIdleAnimationERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x0a0c080 _ZNK3per14NamedFunctions43findSetPineappleStatusOrChangeIdleAnimationERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x0c0a470 _ZNK3per14NamedFunctions30findPutMermaidScaleOrSlideMoveERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
// family 0x0c6f720 _ZNK3per14NamedFunctions51findShowNextInstrumentOrPlayInstrumentTailorChannelERNSt3__18functionIFvNS_3ArgILi301EEEEEERK4Name
