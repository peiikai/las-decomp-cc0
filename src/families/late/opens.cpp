// Opens a screen while the player is there and goes on when it is closed. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "ui/After.h"
#include "actor/Ui.h"
#define USED __attribute__((used))

namespace opens {
struct Closed {};
typedef After<Closed> AfterClosed;
struct Manager {                                                    // PlayerManager once more, with run counts of its own
    Manager();                                                      // 0x0007370
    static void destroy(Manager* p);                                // 0x001bcf0
    static Manager& instance() {
        if (!sInstance) {
            sInstance.reset(new Manager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x4a8];
    struct World* mWorld;                                           // 0x4a8
    char _4b0[0x6c0 - 0x4b0];
    static std::unique_ptr<Manager, void (*)(Manager*)> sInstance;  // 0x1c97188
};
struct Part {                                                       // guess: something the level knows, with its type in another place than Object
    virtual ~Part(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual bool isKindOf(const Type& t) const;                     // 0x28
};
struct Holder : Part { static const Type& type() { return TypeOf<Holder>::get(); } char _8[0x200]; struct Stage* mStage; };
struct Level { char _0[0x618]; std::shared_ptr<Part> mHolder; };
void levelOf(NOESCAPE std::shared_ptr<Level>* out, World* world);
MAKER std::shared_ptr<Level> levelOf(World* world) { std::shared_ptr<Level> made; levelOf(&made, world); return made; }      // 0x0011b70
inline std::shared_ptr<Holder> holderCast(const std::shared_ptr<Part>& p) {
    const Type& type = TypeOf<Holder>::get();
    if (p && p->isKindOf(type)) return std::shared_ptr<Holder>(p, static_cast<Holder*>(p.get()));       // p asked each time: a local copy of the pointer keeps a needless test
    return std::shared_ptr<Holder>();
}
struct Opened : AfterClosed::Ending {};
struct Screens {                                                    // the same object as in ui/Later.h
    Screens();                                                      // 0x0ecc6e0
    ~Screens();                                                     // 0x0ec04b0
    static Screens& instance() {
        static Screens screens;                                     // 0x1c971c0
        return screens;
    }
    void openInto(NOESCAPE std::shared_ptr<Opened>* out, int kind);
    MAKER std::shared_ptr<Opened> open(int kind) { std::shared_ptr<Opened> made; openInto(&made, kind); return made; }     // 0x0ed9c00
    char _0[0x980];
};
USED void openOther(Screens& screens, int kind) { screens.open(kind); }        // not in the game: keeps `open` from knowing its object

struct Menu {
    char _0[0x230];
    int mScreens[3];                                                // 0x230
    char _23c;
    unsigned char mChoice;                                          // 0x23d
    void openChoice();
    void openScreen();
    void closed(int kind);
};
// family 0x0ee8070 _ZN5opens4Menu10openChoiceEv
inline void Menu::openScreen() {
    std::shared_ptr<Level> level = levelOf(Manager::instance().mWorld);
    if (!level) return;
    std::shared_ptr<Holder> holder = holderCast(std::shared_ptr<Part>(level->mHolder));
    if (!holder) return;
    int kind = mScreens[mChoice];
    std::shared_ptr<Opened> opened = Screens::instance().open(kind);
    AfterClosed::end(opened, [this, opened, kind](Closed) { closed(kind); });
}
USED void Menu::openChoice() { openScreen(); }
}
