// Shows or hides a layer, as an event says ("visible"). Names are guesses.
// build: lto ../lib/types.cpp
#include <mutex>
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

struct Params { void* mData; ~Params() {} };                          // its destructor does nothing here (guess)
bool getBool(const Params& p, const Name& name);                    // 0x109f7b0
namespace shows {
template <int N> struct Tag {};
template <int N> struct Opening : After<Tag<N>>::Ending {};
struct Menu { void hide(); };                                       // 0x0f41400
template <int N> struct Layer { char _0[0x78]; Menu mMenu; };
template <int N> struct Locked {                                    // Locked of ui/Later.h with run counts of its own
    Locked() = default;
    Locked(Locked&&) = default;
    virtual ~Locked() {}
    explicit operator bool() const { return bool(mLayer); }
    std::shared_ptr<Layer<N>> get() const { return mLayer; }
    std::unique_lock<std::recursive_mutex> mLock;                   // 0x08
    std::shared_ptr<Layer<N>> mLayer;                               // 0x18
};
template <int N> struct Screens {
    Screens();                                                      // 0x0ecc6e0
    ~Screens();                                                     // 0x0ec04b0
    static Screens& instance() {
        static Screens screens;                                     // 0x1c971c0
        return screens;
    }
    MAKER std::shared_ptr<Opening<N>> open(int kind) { std::shared_ptr<Opening<N>> made; openInto(&made, kind); return made; }     // 0x0ed9c00
    void openInto(NOESCAPE std::shared_ptr<Opening<N>>* out, int kind);
    char _0[0x980];
};
template <int N> void lockInto(NOESCAPE Locked<N>* out);
template <int N> MAKER Locked<N> lockLayer(Screens<N>&) { Locked<N> made; lockInto(&made); return made; }        // 0x016ecb0
template <int N> struct Watched { char _0[0x43]; unsigned char mFlags; };          // guess
template <int N> inline bool isGood(std::shared_ptr<Watched<N>> p) { return p && !(p->mFlags & 0x40); }
inline bool isShown(Params p) { return getBool(p, Name("visible", 7)); }
}
// ---- one number for each function
namespace shows {
struct Shower23 { std::shared_ptr<Watched<23>> mWatched; void operator()(const Params& p); };
struct Then23 { Shower23* mSelf; void operator()(Tag<23>) const; };
// family 0x0741bc0 _ZN5shows8Shower23clERK6Params
USED void Shower23::operator()(const Params& p) {
    if (!isGood<23>(mWatched)) return;
    if (isShown(p)) {
        std::shared_ptr<Opening<23>> opening = Screens<23>::instance().open(0x21);
        After<Tag<23>>::end(opening, Then23{this});
    } else {
        Locked<23> layer = lockLayer<23>(Screens<23>::instance());
        if (layer) layer.get()->mMenu.hide();
    }
}
USED void other23(Screens<23>& s, int kind) { s.open(kind); lockLayer<23>(s); }
}
