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
struct Shower22 { std::shared_ptr<Watched<22>> mWatched; void operator()(const Params& p); };
struct Then22 { Shower22* mSelf; void operator()(Tag<22>) const; };
// family 0x053a9e0 _ZN5shows8Shower22clERK6Params
USED void Shower22::operator()(const Params& p) {
    if (!isGood<22>(mWatched)) return;
    if (isShown(p)) {
        std::shared_ptr<Opening<22>> opening = Screens<22>::instance().open(0x21);
        After<Tag<22>>::end(opening, Then22{this});
    } else {
        Locked<22> layer = lockLayer<22>(Screens<22>::instance());
        if (layer) layer.get()->mMenu.hide();
    }
}
USED void other22(Screens<22>& s, int kind) { s.open(kind); lockLayer<22>(s); }
}
