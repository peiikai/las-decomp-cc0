// build: lto layer_pointers.cpp
// The page with the player's own dungeons: leaves with a text or a new screen. Names are guesses.
#include "actor/std.h"
#include "ui/Rows.h"
#define USED __attribute__((used))
struct PanelPage;                                                   // guess: one entry of the list
LAYER_POINTER(PanelPage)
struct PanelData { unsigned char mCanSend : 1; };
struct PanelPage { char _0[0x1600]; PanelData* mData; bool canSend() const { return mData->mCanSend; } };
namespace ui {
struct Text { Text(const char* text, size_t length) : mData(text), mLength(length) {} const char* mData; size_t mLength; };
template <int N> struct Answer {};
typedef std::function<void(Answer<1>)> Closed;
void tell(const Text& a, const Text& b, int more, const Closed& closed);       // 0x0f05350, later_text.cpp
inline void say(const Text& a, const Text& b, Closed closed) { tell(a, b, 0, closed); }
struct Book { Book(); ~Book(); char _0[0x15e2]; unsigned char m15e2; bool m15e3; char _1[0x1920 - 0x15e4]; static std::unique_ptr<Book> sInstance;
    static Book& instance() { if (!sInstance) sInstance.reset(new Book); return *sInstance; } };                // guess, 0x1cb9fb8
struct StepsAt { void change(unsigned char step) noexcept; char _0[0x10]; };
struct PanelMenu {
    USED void send(); void next();
    char _0[0x1e0]; StepsAt mSteps; char _1f0[0x3f00 - 0x1f0]; std::weak_ptr<PanelPage> mPage; int mCount;
};
USED void PanelMenu::send() {
    if (!Book::instance().m15e3) {
        if (mCount < 1) return;
        if (mPage.lock()->canSend()) {
            say(Text("UI:PnlMenuSendOK", 16), Text("UI:PnlMenuEditQuit", 18), [this](Answer<1>) { next(); });
            Sounds::instance();
            playSound(SoundName{"SE_SY_DECIDE", 12}, nullptr, 1.0f, 1.0f);
            mSteps.change(3);
        } else {
            Sounds::instance();
            playSound(SoundName{"SE_SY_BEEP", 10}, nullptr, 1.0f, 1.0f);
        }
    } else {
        auto opened = Screens::instance().open(4);
        afterEnd(opened, [](Over) {});
        Sounds::instance();
        playSound(SoundName{"SE_SY_DECIDE", 12}, nullptr, 1.0f, 1.0f);
        mSteps.change(4);
    }
}
USED void others(Screens& screens, int kind) { screens.open(kind); }
}
// family 0x0f27490 _ZN2ui9PanelMenu4sendEv
