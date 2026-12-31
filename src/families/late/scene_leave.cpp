// Leaves the game for another scene: stops the player, waits for three things together and goes on. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#include <arm_neon.h>
#define USED __attribute__((used))

namespace nn { namespace oe { void setMode(int mode); } }           // guess, 0x14314b0
namespace flashes { void s12(); }                                  // 0x0838840
void m_f88ef0();
namespace leave { template <int N> struct Tag {}; struct Pad { char _0[0x301]; bool mHeld; }; }
// ---- one number for each function
namespace leave {
struct Player95 {                                                   // PlayerManager with run counts of its own
    Player95();                                                     // 0x0007370
    static void destroy(Player95* p);                               // 0x001bcf0
    static Player95& instance() {
        if (!sInstance) {
            sInstance.reset(new Player95);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    void stop() {
        if (m4e5) return;
        nn::oe::setMode(1);
        if (mPad) mPad->mHeld = false;
        m4e3 = m4e2;
        m4e1 = m4e2;
        m4e0 = m4e2;
        m4e5 = true;
    }
    void leave() { m4e2 = false; m649 = true; }
    char _0[0x4e0];
    bool m4e0, m4e1, m4e2, m4e3, m4e4, m4e5;                        // 0x4e0
    char _4e6[0x560 - 0x4e6];
    Pad* mPad;                                                      // 0x560
    char _568[0x649 - 0x568];
    bool m649;                                                      // 0x649
    char _64a[0x6c0 - 0x64a];
    static std::unique_ptr<Player95, void (*)(Player95*)> sInstance;        // 0x1c97188
};
typedef After<Tag<95>>::Ending Ending95;
struct Both95 : Ending95 {};                                        // over when both are
void bothInto95(NOESCAPE std::shared_ptr<Both95>* out, const std::shared_ptr<Ending95>& a, const std::shared_ptr<Ending95>& b);
MAKER std::shared_ptr<Both95> both95(const std::shared_ptr<Ending95>& a, const std::shared_ptr<Ending95>& b) { std::shared_ptr<Both95> made; bothInto95(&made, a, b); return made; }     // 0x00dc880
struct Box95 { float32x4_t mMin = {1.17549435e-38f, 1.17549435e-38f, 1.17549435e-38f, 0}; float32x4_t mMax = {3.40282347e+38f, 3.40282347e+38f, 3.40282347e+38f, 0}; };
struct Loader95a {                                                  // guess, 0x80 bytes
    static void destroy(Loader95a* p);                              // 0x014d420
    static Loader95a& instance() {
        if (!sInstance) {
            sInstance.reset(new Loader95a);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    Loader95a() : _30(nullptr), _38(0), _70(0) {}
    void waitInto(NOESCAPE std::shared_ptr<Ending95>* out);
    MAKER std::shared_ptr<Ending95> wait() { std::shared_ptr<Ending95> made; waitInto(&made); return made; }           // 0x014ed00
    std::shared_ptr<Ending95> mWait;
    char _10[0x20];
    void* _30;
    int _38;
    char _3c[4];
    Box95 mBox;                                                     // 0x40
    char _60[0x10];
    int _70;
    char _74[0xc];
    static std::unique_ptr<Loader95a, void (*)(Loader95a*)> sInstance;        // 0x1cad220
};
struct Loader95b {                                                  // guess, 0x58 bytes
    static void destroy(Loader95b* p);                              // 0x0e4bae0
    static Loader95b& instance() {
        if (!sInstance) {
            sInstance.reset(new Loader95b);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    void waitInto(NOESCAPE std::shared_ptr<Ending95>* out);
    MAKER std::shared_ptr<Ending95> wait() { std::shared_ptr<Ending95> made; waitInto(&made); return made; }           // 0x0e4d6a0
    void* _0 = nullptr;
    void* _8[10] = {};
    static std::unique_ptr<Loader95b, void (*)(Loader95b*)> sInstance;        // 0x1cc1c28
};
struct Save95 {                                                     // guess: the state of the game, with a copy to go back to
    struct State { char _0[0x5ee0]; };
    struct Kept { char _0[0x20]; State mState; };
    State mState;
    char _5ee0[0x6608 - 0x5ee0];
    Kept* mKept;                                                    // 0x6608
    char _6610[0x60];
    int mWhich;                                                     // 0x6670
    void restore() {
        if (mWhich == -1) return;
        memcpy(this, &mKept->mState, sizeof(State));
        mWhich = -1;
    }
    static Save95 sSave;                                            // 0x1cbb220
};
struct Scene95 {
    void leave();
    void waitInto(NOESCAPE std::shared_ptr<Ending95>* out);
    MAKER std::shared_ptr<Ending95> wait() { std::shared_ptr<Ending95> made; waitInto(&made); return made; }           // 0x08389b0
};
struct Left95 { Scene95* mScene; void operator()(Tag<95>) const; };
// family 0x0837980 _ZN5leave7Scene955leaveEv
USED void Scene95::leave() {
    Player95::instance().stop();
    flashes::s12();
    m_f88ef0();
    std::shared_ptr<Ending95> a = wait();
    std::shared_ptr<Ending95> b = Loader95a::instance().wait();
    std::shared_ptr<Ending95> c = Loader95b::instance().wait();
    Save95::sSave.restore();
    After<Tag<95>>::end(both95(both95(a, b), c), Left95{this});
}
USED void useScene95(Scene95& s, Loader95a& a, Loader95b& b) { s.wait(); a.wait(); b.wait(); }
}
