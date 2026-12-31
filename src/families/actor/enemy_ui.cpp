// Shows and hides the bar of a boss for its event. Every class with a boss event has its own copy. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Ui.h"

namespace per {
inline unsigned short idOf(const Actor& a) { return *(const unsigned short*)((const char*)&a + 0xa0); }

INL void Event::showBar() {
    LockedLayer layer = lockBossLayer(UiManager::instance());
    if (layer.mLayer) {
        auto shown = layer.mLayer;
        unsigned short id = idOf(*mActor);
        shown->mBar.setBoss(id);
        shown->mBar.show();
    }
}

struct BarShown { Event* mEvent; __attribute__((used)) void operator()() const { mEvent->showBar(); } };       // a lambda in the game
// family 0x016f0b0 _ZNK3per8BarShownclEv

// Other layers are opened with other numbers elsewhere.
__attribute__((used)) std::shared_ptr<OpenedLayer> openLayer(UiManager& ui, int id) { return ui.open(id); }

// family 0x016e820 _ZN3per5Event6showUiERK6Params
__attribute__((used)) void Event::showUi(const Params& from) {
    if (!isActorAlive()) return;
    if (getBool(Params(from), Name("visible", 7))) {
        auto opened = UiManager::instance().open(33);
        whenEnded(opened, BarShown{this});
    } else {
        LockedLayer layer = lockBossLayer(UiManager::instance());
        if (layer.mLayer) {
            auto shown = layer.mLayer;
            shown->mBar.hide();
        }
    }
}

}
