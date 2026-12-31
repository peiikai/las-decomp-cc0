// Steps of one menu (step machine of 0x0efa150): wait for the end of the opening clip, ask what the player chose, go on. Names are guesses.
#include "actor/std.h"
#include "ui/Part.h"
#define KEEP __attribute__((used))
unsigned short frameCount(const nn::ui2d::Animator* animation);     // 0x114c910
namespace ui {
enum : unsigned char { cChosen = 0, cSecond = 1, cCancelled = 0xff };
inline bool isDone(unsigned char choice) { return choice == cCancelled || choice == cChosen; }
struct MenuSteps { void change(unsigned char step); };              // 0x0efa150
struct Menu {
    unsigned char choose(int count);                                // 0x0eff5b0
    bool isOpen() const { return mOpening->mFrame == frameCount(mOpening.mObject); }
    void go(unsigned char next) { m1250 = next; mSteps.change(5); }
    template <unsigned char NEXT, int BACK> KEEP void waitForChoice() {
        if (!isOpen()) return;
        unsigned char choice = choose(2);
        if (choice != cCancelled) {                                 // two ifs: one condition for both gives another order
            if (choice != cSecond) {
                if (choice != cChosen) return;
                if (BACK >= 0) m1258 = BACK;
                go(NEXT);
                return;
            }
        }
        go(0x28);
    }
    void hideHint() {
        if (!mHasHint || !mIsHintOn) return;
        mHint[0]->setEnabled(false); mHint[1]->setEnabled(false); mHint[2]->setEnabled(false);
        mHint[3]->setEnabled(true); mHint[3]->playAuto(1.0f);
        mIsHintOn = false;
    }
    template <unsigned char NEXT> KEEP void waitForKey() {
        if (!isOpen()) return;
        unsigned char choice = choose(0);
        if (isDone(choice)) { hideHint(); go(NEXT); }
    }
    char _000[0x80];
    MenuSteps mSteps;                                               // 0x80
    char _081[0xa70 - 0x81];
    Animation mOpening;                                             // 0xa70
    char _a88[0xc90 - 0xa88];
    bool mHasHint;                                                  // 0xc90
    char _c91[0xcb0 - 0xc91];
    Animation mHint[4];                                             // 0xcb0
    bool mIsHintOn;                                                 // 0xd10
    char _d11[0x1250 - 0xd11];
    unsigned char m1250; char _1251[7]; unsigned char m1258;
};
template void Menu::waitForChoice<0x1b, -1>(); template void Menu::waitForChoice<3, -1>(); template void Menu::waitForChoice<0x1a, -1>();
template void Menu::waitForChoice<0x1b, 0>(); template void Menu::waitForChoice<0x1b, 1>();
template void Menu::waitForKey<0x24>(); template void Menu::waitForKey<0x28>();
}
// family 0x0efafb0 _ZN2ui4Menu13waitForChoiceILh27ELin1EEEvv
// family 0x0efb0c0 _ZN2ui4Menu13waitForChoiceILh3ELin1EEEvv
// family 0x0efbbd0 _ZN2ui4Menu13waitForChoiceILh26ELin1EEEvv
// family 0x0efb200 _ZN2ui4Menu13waitForChoiceILh27ELi0EEEvv
// family 0x0efbaa0 _ZN2ui4Menu13waitForChoiceILh27ELi1EEEvv
// family 0x0efac10 _ZN2ui4Menu10waitForKeyILh36EEEvv
// family 0x0efb900 _ZN2ui4Menu10waitForKeyILh40EEEvv
