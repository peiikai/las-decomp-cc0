// Steps of the flow that saves, loads or clears: each starts something and goes on when it is over. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace files {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Work : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending {};
template <int N> struct WorkOf : Work<N> {};                       // what the maker hands back
template <int N> struct Player {                                    // PlayerManager with run counts of its own
    Player();                                                       // 0x0007370
    static void destroy(Player* p);                                 // 0x001bcf0
    static Player& instance() {
        if (!sInstance) {
            sInstance.reset(new Player);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x60];
    char mSave[0x660];                                              // 0x60
    static std::unique_ptr<Player, void (*)(Player*)> sInstance;    // 0x1c97188
};
struct Slot { void* mData; size_t mSize; };                         // guess
template <int N> struct Place {}; template <int N> struct PlaceOf : Place<N> { virtual ~PlaceOf(); };
template <int N> void placeInto(NOESCAPE std::shared_ptr<PlaceOf<N>>* out, Slot slot);
template <int N> MAKER std::shared_ptr<PlaceOf<N>> placeOf(Slot slot) { std::shared_ptr<PlaceOf<N>> made; placeInto(&made, slot); return made; }          // 0x0869cf0
template <int N> struct Saver {                                     // 4 bytes
    Saver() : mBusy(0) {}
    static void destroy(Saver* p);                                  // 0x000c440
    static Saver& instance() {
        if (!sInstance) {
            sInstance.reset(new Saver);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    struct Job { Job(const std::shared_ptr<Place<N>>& place) : mPlace(place) {} char _0[0x78]; std::shared_ptr<Place<N>> mPlace; };        // guess
    void startInto(NOESCAPE std::shared_ptr<Work<N>>* out, char* save, Job* job);
    MAKER std::shared_ptr<Work<N>> start(char* save, const std::shared_ptr<Place<N>>& place) { std::shared_ptr<Work<N>> made; startInto(&made, save, new Job(place)); return made; }
    void startOfInto(NOESCAPE std::shared_ptr<WorkOf<N>>* out, char* save, Job* job);
    MAKER std::shared_ptr<WorkOf<N>> startOf(char* save, const std::shared_ptr<Place<N>>& place) { std::shared_ptr<WorkOf<N>> made; startOfInto(&made, save, new Job(place)); return made; }
    // 0x0869e50, 0x086a200, 0x086b030, 0x086b970
    int mBusy;
    static std::unique_ptr<Saver, void (*)(Saver*)> sInstance;      // 0x1cc6da8
};
}
// ---- one number for each function
// 0x086b200, a call in Flow91 only
namespace std { inline namespace __1 { template <> __attribute__((noinline)) inline shared_ptr<files::WorkOf<91>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } } }
namespace files {
struct Flow91 {
    void step();
    void* _0;
    Slot mSlot;                                                     // 0x08
    char _18[0x84 - 0x18];
    int mState;                                                     // 0x84
    std::shared_ptr<Work<91>> mWork;                                // 0x88
};
struct Done91 { Flow91* mFlow; void operator()(Tag<91>) const; };
// family 0x086aba0 _ZN5files6Flow914stepEv
USED void Flow91::step() {
    char* save = Player<91>::instance().mSave;
    mState = 5;
    mWork = Saver<91>::instance().startOf(save, placeOf<91>(mSlot));
    After<Tag<91>>::end(mWork, Done91{this});
}
}
namespace files {
struct Flow92 {
    void step();
    void* _0;
    Slot mSlot;                                                     // 0x08
    char _18[0x84 - 0x18];
    int mState;                                                     // 0x84
    std::shared_ptr<Work<92>> mWork;                                // 0x88
};
struct Done92 { Flow92* mFlow; void operator()(Tag<92>) const; };
// family 0x086a200 _ZN5files6Flow924stepEv
USED void Flow92::step() {
    char* save = Player<92>::instance().mSave;
    mState = 2;
    mWork = Saver<92>::instance().startOf(save, placeOf<92>(mSlot));
    After<Tag<92>>::end(mWork, Done92{this});
}
}
namespace files {
struct Flow93 {
    void step();
    void* _0;
    Slot mSlot;                                                     // 0x08
    char _18[0x84 - 0x18];
    int mState;                                                     // 0x84
    std::shared_ptr<Work<93>> mWork;                                // 0x88
};
struct Done93 { Flow93* mFlow; void operator()(Tag<93>) const; };
// family 0x086a6d0 _ZN5files6Flow934stepEv
USED void Flow93::step() {
    char* save = Player<93>::instance().mSave;
    mState = 4;
    mWork = Saver<93>::instance().startOf(save, placeOf<93>(mSlot));
    After<Tag<93>>::end(mWork, Done93{this});
}
}
