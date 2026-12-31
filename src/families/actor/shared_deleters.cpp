// A shared pointer with a deleter of its own: std::shared_ptr<T>(p, deleter). When there is no memory for the owner, the object is deleted
// and the exception goes on; that is the "catch everything and throw again" at the end of each of these. The deleters are empty classes.
// Names are guesses.
#include "actor/Way.h"
#include <string>

#include "actor/shared_ends.h"

namespace per {
template <int N> struct Shown { virtual ~Shown(); };          // its destructor is virtual
template <int N> struct Plain { ~Plain(); };
}

#define SHARED(T, D) template __attribute__((used)) std::shared_ptr<T>::shared_ptr(T*, D, __nat);
// family 0x0fdb140 _ZNSt3__110shared_ptrIN3per5ShownILi1EEEEC2IS3_4EndsEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
SHARED(per::Shown<1>, Ends)
// family 0x0019ac0 _ZNSt3__110shared_ptrIN3per5PlainILi1EEEEC2IS3_4EndsEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
SHARED(per::Plain<1>, Ends)
// family 0x0e07650 _ZNSt3__110shared_ptrIiEC2IiNS_14default_deleteIA_iEEEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS7_PiEE5valueENS1_5__natEE4typeE
SHARED(int, std::default_delete<int[]>)
// family 0x10c6650 _ZNSt3__110shared_ptrIN3per5ShownILi1EEEEC2IS3_6EndsUiEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
SHARED(per::Shown<1>, EndsUi)

// The way of a thing, or standing still. wayOf is in way_of.cpp: it was not in the same source, or it would have been put in here.
template <int At> __attribute__((used)) void wayFor(std::shared_ptr<Way>* out, WayMover<At>* m) {
    if (m->mEnd) { WayGoal to{m->mPlace, m->mEnd}; wayOf(out, (WayStep*)m, to, m->mTime); return; }
    new (out) std::shared_ptr<Way>(still());
}
// family 0x00f3b10 _Z6wayForILi720EEvPNSt3__110shared_ptrI3WayEEP8WayMoverIXT_EE
template void wayFor<0x2d0>(std::shared_ptr<Way>*, WayMover<0x2d0>*);
// family 0x00f8390 _Z6wayForILi752EEvPNSt3__110shared_ptrI3WayEEP8WayMoverIXT_EE
template void wayFor<0x2f0>(std::shared_ptr<Way>*, WayMover<0x2f0>*);
// Asks the one that stands still.
// family 0x0095020 _Z11nextOfStillv
__attribute__((used)) Way* nextOfStill() { return still()->next(); }

// A text that is shared: a copy of `size` characters and a 0 behind them.
struct SharedText {
    static std::shared_ptr<char> copied(const char* s, unsigned long size) {
        std::shared_ptr<char> p(new char[size + 1], std::default_delete<char[]>());
        std::char_traits<char>::copy(p.get(), s, size); p.get()[size] = 0; return p;
    }
    SharedText(std::shared_ptr<char> p, unsigned long size) : mOwner(p), mText(p.get()), mSize(size) {}
    std::shared_ptr<char> mOwner; const char* mText; unsigned long mSize;
};
// family 0x0023df0 _Z8makeTextP10SharedTextPKcm
__attribute__((used)) void makeText(SharedText* p, const char* s, unsigned long size) { std::shared_ptr<char> t = SharedText::copied(s, size); new (p) SharedText(t, size); }
