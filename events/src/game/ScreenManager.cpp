// Opens and closes the screens of the user interface.
#include "game/Hud.h"

// 0x0ed9c00 _ZN13ScreenManager4openEi
std::shared_ptr<ScreenOpening> ScreenManager::open(int kind) {
    for (const Opening& opening : mOpenings)
        if (opening.mKind == kind) return opening.mOpening;
    Opening opening = {std::make_shared<ScreenOpening>(), kind};
    mOpenings.push_back(opening);
    return opening.mOpening;
}

// 0x0846e20 _ZN13ScreenManager4findI12LayoutScreenEE12LockedScreenIT_Ei
// 0x0eda1b0 _ZN13ScreenManager5closeEi
void ScreenManager::close(int kind) {
    for (int closing : mClosing)
        if (closing == kind) return;
    mClosing.push_back(kind);
    std::shared_ptr<LayoutScreen> screen;
    screen = find<LayoutScreen>(kind).get();
    leaveSlot(screen);
}

// 0x0ed0e00 _ZN13ScreenManager9leaveSlotERKNSt3__110shared_ptrI12LayoutScreenEE
void ScreenManager::leaveSlot(const std::shared_ptr<LayoutScreen>& screen) {
    if (!screen) return;
    int kind = screen->kind();
    for (Slot& slot : mSlots) {
        if (slot.mKind != kind) continue;
        mEntries.remove(slot.mEntry);
        slot.clear();
        return;
    }
}
