// Goes back from a menu to the game when the menu has closed. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace nn { namespace oe { void setMode(int mode); } }           // guess, 0x14314b0
namespace leave { template <int N> struct Tag {}; struct Pad { char _0[0x301]; bool mHeld; }; }
// ---- one number for each function
namespace leave {
struct Player94 {                                                   // PlayerManager with run counts of its own
    Player94();                                                     // 0x0007370
    static void destroy(Player94* p);                               // 0x001bcf0
    static Player94& instance() {
        if (!sInstance) {
            sInstance.reset(new Player94);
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
    static std::unique_ptr<Player94, void (*)(Player94*)> sInstance;        // 0x1c97188
};
struct Menu94 {
    virtual ~Menu94(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual std::shared_ptr<After<Tag<94>>::Ending> close(bool atOnce);
    void leave();
    char _8[0x3f0];
    unsigned char mState;                                           // 0x3f8
};
struct Closed94 { Menu94* mMenu; void operator()(Tag<94>) const; };
// family 0x08646c0 _ZN5leave6Menu945leaveEv
USED void Menu94::leave() {
    mState = 2;
    Player94::instance().stop();
    Player94::instance().leave();
    After<Tag<94>>::end(close(false), Closed94{this});
}
}
