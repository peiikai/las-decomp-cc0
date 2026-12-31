// Closes everything with a fade when the game has to stop. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace pause {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Fade : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending {};
template <int N> void fadeInto(NOESCAPE std::shared_ptr<Fade<N>>* out, float seconds);
template <int N> MAKER std::shared_ptr<Fade<N>> fadeOut(float seconds) { std::shared_ptr<Fade<N>> made; fadeInto<N>(&made, seconds); return made; }       // 0x07f3c90
}
// ---- one number for each function
namespace pause {
struct Player97 {                                                   // PlayerManager with run counts of its own
    Player97();                                                     // 0x0007370
    static void destroy(Player97* p);                               // 0x001bcf0
    static Player97& instance() {
        if (!sInstance) {
            sInstance.reset(new Player97);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x510];
    bool mPaused;                                                   // 0x510
    char _511[0x6c0 - 0x511];
    static std::unique_ptr<Player97, void (*)(Player97*)> sInstance;        // 0x1c97188
};
struct Screens97 {
    Screens97();                                                    // 0x0ecc6e0
    ~Screens97();                                                   // 0x0ec04b0
    static Screens97& instance() { static Screens97 screens; return screens; }
    void show(bool on);                                             // 0x0ed0040
    char _0[0x100];
};
struct Faded97 { void operator()(Tag<97>) const; };
// family 0x0851090 _ZN5pause7pause97Eb
inline void fadeAway97() {                                          // in line in the game too: only so its last block has its own _Unwind_Resume
    std::shared_ptr<Fade<97>> fade = fadeOut<97>(0.5f);
    After<Tag<97>>::end(fade, Faded97{});
}
USED void pause97(bool on) {
    if (!on) return;
    Player97::instance().mPaused = true;
    Screens97::instance().show(false);
    fadeAway97();
}
USED void other97(float t, std::shared_ptr<Fade<97>>* out) { *out = fadeOut<97>(t); }
}
