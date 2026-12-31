// build: lto layer_pointers.cpp
// More functions that start something and go on when it is over, here together with a layer or a colour over the picture. Names are guesses.
#include "actor/std.h"
#include "ui/Rows.h"
#include "ui/LayerClasses.h"
#define USED __attribute__((used))
namespace uiflash {
struct StepsAt { void change(unsigned char step) noexcept; };
void setMainFlag(bool on);                                          // 0x0f8d580
void m_f88ef0();                                                    // 0x0f88ef0
inline void flashNow(RowRef<Row24> row, int how) { flash(row, how); }
struct Fader { static void fadeMusic(int frames); static void fadeAll(int frames); };               // 0x009b550, 0x00adab0

struct BookPages { void show(int page, int line, bool isNew); char _0[0x80]; StepsAt mSteps; };     // the layer 0x15; show: 0x0f7d580
USED void openBook() {
    auto layer = lockLayer<Layer15_2>(Screens::instance(), 0x15);
    if (layer) {
        reinterpret_cast<BookPages*>(layer.get().get())->show(0, 0, false);
        reinterpret_cast<BookPages*>(layer.get().get())->mSteps.change(4);
    } else {
        auto opened = Screens::instance().open(0x15);
        afterEnd(opened, [opened](Over) {});
    }
}
struct Opener { USED void m_e89ab0(); void prepare(); void next(); };
USED void Opener::m_e89ab0() {
    prepare();                                                      // 0x0e89f80
    flashNow(Flashes::instance().row(0xe), 2);
    auto opened = Screens::instance().open(0x1f);
    afterEnd(opened, [this, opened](Over) { next(); });
}
struct Ender {
    USED void m_ebf000(); void next();
    char _0[0x108c0]; unsigned char m108c0; char _1[3]; bool m108c4; char _2[3]; float m108c8;
};
USED void Ender::m_ebf000() {
    if (Fade::sCurrent && !Fade::sCurrent->isOver()) return;
    m108c4 = false;
    auto fade = fadeOut(m108c0, true);
    afterEnd(fade, [fade, this](Over) { next(); });
    flashNow(Flashes::instance().row(9), 0);
    Sounds::instance();
    Fader::fadeMusic(30);
    Sounds::instance();
    Fader::fadeAll(30);
    m_f88ef0();
    m108c8 = 1.0f;
    setMainFlag(true);
}
// Not in the game: other arguments, so that the ones above stay arguments.
USED void others(Screens& screens, int kind, bool flag) { screens.open(kind); fadeOut(kind, flag); }
}
// family 0x0ead450 _ZN7uiflash8openBookEv
// family 0x0e89ab0 _ZN7uiflash6Opener8m_e89ab0Ev
// family 0x0ebf000 _ZN7uiflash5Ender8m_ebf000Ev
