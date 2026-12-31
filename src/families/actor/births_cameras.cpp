// The cameras of both players, asked for with the same kind of record as in births.cpp. Fits only -O3. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp
// level: O3
#include "actor/Birth.h"
#include "util/Random.h"
#pragma GCC visibility pop
#include <functional>
#include <math.h>
#include <list>
#include <array>
#include <vector>
#pragma GCC visibility push(hidden)
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
struct View67 : Object {};
struct Viewer67 : Effect<67> {};                                    // guess: the camera that is shown
struct Factory67 {                                                  // ThingFactory of actor/Thing.h
    static void destroy(Factory67* f);                              // 0x0030bc0
    static Factory67& instance() {
        if (!sInstance) {
            sInstance.reset(new Factory67);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    int mCount = 0;
    static std::unique_ptr<Factory67, void (*)(Factory67*)> sInstance;            // 0x1cc6d88
};
void createInto(NOESCAPE std::shared_ptr<Viewer67>* out, Factory67* f, NOESCAPE const Birth<67>* const& birth, NOESCAPE const std::shared_ptr<Level<67>>& level, NOESCAPE const Words& name, NOESCAPE const std::shared_ptr<View67>& view, NOESCAPE const int& order);
MAKER std::shared_ptr<Viewer67> create67(Factory67* f, NOESCAPE const Birth<67>* const& birth, NOESCAPE const std::shared_ptr<Level<67>>& level, NOESCAPE const Words& name, NOESCAPE const std::shared_ptr<View67>& view, NOESCAPE const int& order) { std::shared_ptr<Viewer67> made; createInto(&made, f, birth, level, name, view, order); return made; }       // 0x00be3e0
struct NameBuffer67 { char mText[0x10] = {}; size_t mLength = 0; };
void printInto(NameBuffer67* out, NOESCAPE const Words& pattern, NOESCAPE const size_t& number);     // 0x00be330
struct Events67 { bool add(const int& number, const std::function<void()>& call, unsigned events); };           // 0x000e120
struct Players67 {                                                  // the parts of Players that are used here
    char _0[0x54];
    int mNextListener;                                              // 0x054
    char _58[0x250];
    Events67 mEvents;                                               // 0x2a8
    char _2a9[0x2b7];
    std::shared_ptr<View67> mView;                                  // 0x560
};
struct Listener67 {
    template <class Call> void listen(Players67& players, Call call, unsigned events) { mNumber = players.mNextListener++; if (!players.mEvents.add(mNumber, call, events)) mNumber = 0; }
    int mNumber = 0;
};
struct Shown67 {                                                    // 0x50 bytes; the destructor is 0x00bd6f0
    ~Shown67();
    std::shared_ptr<Viewer67> mFirst;
    std::shared_ptr<Object> mOthers[4];
};
struct Cameras67 {                                                  // the cameras of both players; made on the first use
    USED Cameras67();
    void changed();
    Shown67 mShown[2];
    Listener67 mListener;                                           // 0x0a0
};
// family 0x00bdaa0 _ZN5birth9Cameras67C2Ev
Cameras67::Cameras67() {
    Players& players = Players::instance();
    Players67& parts = reinterpret_cast<Players67&>(players);
    auto view = parts.mView;
    auto level = players.level<67>();
    const int order = -10000;
    for (size_t i = 0; i < 2; ++i) {
        Birth<67> birth(0xffff, -1);
        const Birth<67>* given = &birth;
        NameBuffer67 name;
        printInto(&name, Words("MainCamera_{0}P", 15), i + 1);
        mShown[i].mFirst = create67(&Factory67::instance(), given, level, Words(name.mText, name.mLength), view, order);
    }
    mShown[1].mFirst->disable(1);
    mListener.listen(parts, [this] { changed(); }, 0x8ca0);
}
}
