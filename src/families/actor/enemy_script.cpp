// build: lto ../lib/types.cpp
// What the event script of a boss can ask and order by name. Every class with a boss event has its own copy.
// Names are guesses, the texts are from the game.
#include "actor/std.h"
#include "actor/Callbacks.h"

#define KEEP __attribute__((used))
#define NOINLINE __attribute__((noinline))

namespace per {
struct Caller {};                                // who holds the call, not known
struct Step; struct Test;                        // what the script passes to an order and to a question, not known
struct Ended; struct Shown;

// One call from the script. Copied member by member.
struct Call {
    Call(const Call& o) : mName(o.mName), mCaller(o.mCaller), _18(o._18), _20(o._20) {}
    const Name* mName;                           // 0x00
    std::shared_ptr<Caller> mCaller;             // 0x08
    void* _18;
    void* _20;
};

// The same for an order. The run counts show two types here: after an order there usually is a caller to let go, after a question there is not.
struct OrderCaller {};
struct OrderCall {
    OrderCall(const OrderCall& o) : mName(o.mName), mCaller(o.mCaller), _18(o._18), _20(o._20) {}
    const Name* mName;                           // 0x00
    std::shared_ptr<OrderCaller> mCaller;        // 0x08
    void* _18;
    void* _20;
};

typedef std::function<void(Step&)> Order;
typedef std::function<bool(Test&)> Question;

struct Event {
    bool order(Order& out, const OrderCall& call);

    char _0[0x50];
    std::function<void(Ended&)> mOnDead;         // 0x050
    char _80[0x170 - 0x80];
    std::function<void(Shown&)> mOnVisibility;   // 0x170
};
}
void run(const void* captures);                  // stands for the bodies

namespace std { inline namespace __1 {
template <> NOINLINE inline function<void(per::Shown&)>::function(const function& o) {      // 0x016b470
    if (o.__f_ == 0) __f_ = 0;
    else if ((void*)o.__f_ == &o.__buf_) { __f_ = __as_base(&__buf_); o.__f_->__clone(__f_); }
    else __f_ = o.__f_->__clone();
}
template <> NOINLINE inline function<void(per::Shown&)>::function(function&& o) noexcept {  // 0x016df10
    if (o.__f_ == 0) __f_ = 0;
    else if ((void*)o.__f_ == &o.__buf_) { __f_ = __as_base(&__buf_); o.__f_->__clone(__f_); }
    else { __f_ = o.__f_; o.__f_ = 0; }
}
}}

namespace per {
// isSame of Callbacks.h; the number only gives each question its own profile counts.
template <int Call> INL bool is(const Name& a, const char* text) {
    const char *p = a.data(), *q = text;
    if (!p || !q) return p == q;
    if (a.size() != strlen(q)) return false;
    for (const char* end = q + a.size(); q < end;)
        if (*p++ != *q++) return false;
    return true;
}

template <class Call> struct Orders {
    struct DeadDestroy { Event* mEvent; std::function<void(Ended&)> mCallback; Call mCall; void operator()(Step&) const { run(this); } };
    struct DoorOpen { Event* mEvent; Call mCall; void operator()(Step&) const { run(this); } };
    struct DoorClose { Event* mEvent; Call mCall; void operator()(Step&) const { run(this); } };
    struct ItemDrop { Event* mEvent; Call mCall; void operator()(Step&) const { run(this); } };
    struct ShowUi { Event* mEvent; Call mCall; void operator()(Step&) const { run(this); } };
    struct Visibility { Event* mEvent; std::function<void(Shown&)> mCallback; Call mCall; void operator()(Step&) const { run(this); } };
};

KEEP bool Event::order(Order& out, const OrderCall& call) {
    typedef Orders<OrderCall> With;
    if (is<1>(*call.mName, "DeadDestroy")) {
        auto callback = mOnDead;
        out = With::DeadDestroy{this, callback, call};
        return true;
    }
    if (is<2>(*call.mName, "BossRoomDoorOpen")) {
        out = With::DoorOpen{this, call};
        return true;
    }
    if (is<3>(*call.mName, "BossRoomDoorClose")) {
        out = With::DoorClose{this, call};
        return true;
    }
    if (is<4>(*call.mName, "BossItemDrop")) {
        out = With::ItemDrop{this, call};
        return true;
    }
    if (is<5>(*call.mName, "BossShowUI")) {
        out = With::ShowUi{this, call};
        return true;
    }
    if (is<6>(*call.mName, "ModelVisibility")) {
        auto callback = mOnVisibility;
        out = With::Visibility{this, callback, call};
        return true;
    }
    return false;
}

// The assignment of two of the orders, 0x016d6c0 and 0x016dd60.
KEEP void setDeadDestroy(Order& out, Event* event, const std::function<void(Ended&)>& callback, const Call& call) { out = Orders<Call>::DeadDestroy{event, callback, call}; }
KEEP void setVisibility(Order& out, Event* event, const std::function<void(Shown&)>& callback, const Call& call) { out = Orders<Call>::Visibility{event, callback, call}; }

struct SawFirst { Event* mEvent; Call mCall; bool operator()(Test&) const { run(this); return true; } };
struct KindBoss { bool operator()(Test&) const { run(this); return true; } };
struct SkipEnd { bool operator()(Test&) const { run(this); return true; } };

struct Ask {                                     // a lambda in the game
    Event* mEvent;
    KEEP bool operator()(Question& out, const Call& call) const {
        Event* event = mEvent;
    if (is<7>(*call.mName, "CheckSawTheFirstEvent")) {
        out = SawFirst{event, call};
        return true;
    }
    if (is<8>(*call.mName, "CheckKindBoss")) {
        out = KindBoss();
        return true;
    }
    if (is<9>(*call.mName, "CheckSkipEndEvent")) {
        out = SkipEnd();
        return true;
    }
    return false;
    }
};
KEEP bool ask(const Ask& a, Question& out, const Call& call) { return a(out, call); }
}
// family 0x016c270 _ZNK3per3AskclERNSt3__18functionIFbRNS_4TestEEEERKNS_4CallE

// family 0x016d6c0 _ZNSt3__18functionIFvRN3per4StepEEEaSINS1_6OrdersINS1_4CallEE11DeadDestroyEvEERS5_OT_
// family 0x016dd60 _ZNSt3__18functionIFvRN3per4StepEEEaSINS1_6OrdersINS1_4CallEE10VisibilityEvEERS5_OT_
// family 0x016c420 _ZNSt3__18functionIFbRN3per4TestEEEaSINS1_8SawFirstEvEERS5_OT_
// family 0x016d010 _ZN3per5Event5orderERNSt3__18functionIFvRNS_4StepEEEERKNS_9OrderCallE
