// build: lto ../lib/types.cpp
// Tables that are being visited: as long as someone goes through them (the counter is above 0), changes wait until the end.
// Names are guesses.
#include "engine/CallList.h"
#include <unordered_map>

namespace per {
struct Entry { long mValue[2]; };
struct Key { long mId[2]; bool operator==(const Key&) const; };
struct KeyHash { size_t operator()(const Key&) const; };

template <int At, int Counter> struct Visited {
    using Table = std::unordered_map<Key, Entry, KeyHash>;
    __attribute__((used)) void each(const std::function<bool(typename Table::value_type::second_type&)>& visit) {
        ++mVisits; engine::ScopeExit atEnd([this] { left(); });
        for (auto& e : mTable) if (!visit(e.second)) break;
    }
    void left();
    char _0[At - 0x10];    Table mTable; char _t[Counter - At - 0x18]; int mVisits;
};
}
// family 0x0fa8f20 _ZN3per7VisitedILi104ELi144EE4eachERKNSt3__18functionIFbRNS_5EntryEEEE
template struct per::Visited<0x68, 0x90>;
// family 0x0fb4f40 _ZN3per7VisitedILi32ELi312EE4eachERKNSt3__18functionIFbRNS_5EntryEEEE
template struct per::Visited<0x20, 0x138>;

// A list that may be changed while it is being visited: what is added or removed meanwhile is kept aside.
struct Listeners {
    using Table = std::unordered_map<per::Key, per::Entry, per::KeyHash>;
    struct Keys { void* find(per::Key k) const; char _0[0x10]; struct Node { Node* mNext; size_t mHash; per::Key mKey; }* mFirst; char _18[0x10]; };          // find: 0xfb03a0
    void each(const std::function<bool(per::Entry&)>& visit);
    void settle();
    void remove(per::Key k, bool now);                               // 0xfb0190
    void add(const per::Entry& e, const per::Key& k);                // 0xfb1320
    void left(); void settled();
    char _0[0x10]; Table mNow, mAdded; Keys mRemoved; char _88[0x138 - 0x88]; int mVisits, mVisitsNow;
};
// family 0x0fafdf0 _ZN9Listeners4eachERKNSt3__18functionIFbRN3per5EntryEEEE
__attribute__((used)) void Listeners::each(const std::function<bool(per::Entry&)>& visit) {
    ++mVisitsNow; ++mVisits; engine::ScopeExit atEnd([this] { left(); });
    for (auto& e : mNow) { if (mRemoved.find(e.first)) continue; if (!visit(e.second)) return; }
    for (auto& e : mAdded) if (!visit(e.second)) return;
}
// family 0x0fb1190 _ZN9Listeners6settleEv
__attribute__((used)) void Listeners::settle() {
    engine::ScopeExit atEnd([this] { settled(); });
    for (auto* n = mRemoved.mFirst; n; n = n->mNext) remove(n->mKey, false);
    for (auto& e : mAdded) add(e.second, e.first);
}
