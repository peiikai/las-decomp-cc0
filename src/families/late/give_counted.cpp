// Gives something to the first object that is there, with the number of flags that are set in the save data, and then goes on.
// Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))

namespace field {
struct Shared59 {                                                   // 0x1cc1368
    struct Data { char _0[0x88]; unsigned long long mFound; };
    Data* mData;
};
extern Shared59 sShared59;
inline int countBits59(unsigned long long x) {
    x = (x & 0x5555555555555555) + (x >> 1 & 0x5555555555555555);
    x = (x & 0x3333333333333333) + (x >> 2 & 0x3333333333333333);
    x = (x & 0x0707070707070707) + (x >> 4 & 0x0707070707070707);
    x = (x & 0x000f000f000f000f) + (x >> 8 & 0x000f000f000f000f);
    x = (x & 0x0000001f0000001f) + (x >> 16 & 0x0000001f0000001f);
    return (x + (x >> 32)) & 0x7f;
}
}
namespace field { struct Owner59; struct Taker59; }
KEPT_POINTER(field::Owner59)
KEPT_POINTER(field::Taker59)
// ---- one number for each function
namespace field {
template <> struct Loaded<59> {};
typedef After<Loaded<59>>::Ending Ending59;
struct Base59a { virtual ~Base59a(); }; struct Base59b { virtual ~Base59b(); };
struct Given59 : virtual Base59a, virtual Base59b, virtual Ending59 {};
struct Thing59 : Object {};                                         // the class of the pointers that are tested
struct Taker59 : Thing59 {};
struct Owner59 : Object {};
struct Part59;
void ownerInto59(NOESCAPE std::shared_ptr<Owner59>* out, Part59* p);
MAKER std::shared_ptr<Owner59> ownerOf59(Part59* p) { std::shared_ptr<Owner59> made; ownerInto59(&made, p); return made; }          // 0x0a35510
void takerInto59(NOESCAPE std::shared_ptr<Taker59>* out, Owner59* p);
MAKER std::shared_ptr<Taker59> firstTaker59(Owner59* p) { std::shared_ptr<Taker59> made; takerInto59(&made, p); return made; }     // 0x0a331b0
void giveInto59(NOESCAPE std::shared_ptr<Given59>* out, Taker59* to, int count);
MAKER std::shared_ptr<Given59> giveTo59(Taker59* to, int count) { std::shared_ptr<Given59> made; giveInto59(&made, to, count); return made; }        // 0x0c54800
inline bool isThere59(std::shared_ptr<Thing59> p) { return p && !(p->mFlags & ObjectFlags::cDead); }
namespace { struct Then59 { size_t mCount; Shared59& mShared; void operator()(Loaded<59>) const; }; }
void called59(size_t count, Shared59& shared);
inline void Then59::operator()(Loaded<59>) const { called59(mCount, mShared); }
// Not USED: the result address comes in x0 only in a function that is called from inside. The game has no counts for the function itself.
// family 0x0a368c0 _ZN5field7begin59EPNS_6Part59E
MAKER std::shared_ptr<Given59> begin59(Part59* p) {
    int count = countBits59(sShared59.mData->mFound);
    std::shared_ptr<Given59> given;
    std::shared_ptr<Taker59> taker = firstTaker59(ownerOf59(p).get());
    if (isThere59(taker)) given = giveTo59(taker.get(), count);
    After<Loaded<59>>::end(given, Then59{size_t(count), sShared59});
    return given;
}
void keepGiven59(const std::shared_ptr<Given59>& given);
USED void beginBoth59(Part59* p, Part59* q) { keepGiven59(begin59(p)); keepGiven59(begin59(q)); }          // a caller, so that the address of the result comes in x0
}
