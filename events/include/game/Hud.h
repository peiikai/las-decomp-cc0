#pragma once
#include <list>
#include <memory>
#include <mutex>
#include "game/StateMachine.h"
#include "event/EventArgs.h"
#include "game/Tasks.h"
#include "util/Singleton.h"

// Placeholder names: the screens that make up the game's user interface.

// What the drawing thread shares with the game.
struct ScreenThread {
    ScreenThread();   // 0x10db7f0
    ~ScreenThread();  // 0x10db210
    static ScreenThread& instance() {
        static ScreenThread sInstance;  // 0x1cad7b0
        return sInstance;
    }
    char _000[0x6f8];
    std::recursive_mutex mMutex;  // 0x6f8
};

// A screen, locked against the drawing thread for as long as this object lives.
template <class T>
class LockedScreen {
public:
    explicit LockedScreen(const std::shared_ptr<T>& screen) : mLock(ScreenThread::instance().mMutex), mScreen(screen) {}
    explicit LockedScreen(std::nullptr_t) : mLock(ScreenThread::instance().mMutex) {}
    LockedScreen(LockedScreen&&) = default;
    virtual ~LockedScreen() {}
    explicit operator bool() const { return mScreen != nullptr; }
    std::shared_ptr<T> get() const { return mScreen; }

private:
    std::unique_lock<std::recursive_mutex> mLock;
    std::shared_ptr<T> mScreen;
};

struct ScreenAnimator {
    void play(int animation) noexcept;  // 0x07f3380
};

struct RupeeLabel {
    void setText(int text) noexcept;  // 0x0ea9850
};
struct ScreenPart {
    char _00[0x58];
    uint8_t mFlags;  // 0x58
};
struct ScreenLayout {
    char _00[0x18];
    ScreenPart* mRoot;  // 0x18
};
// A type of the game's own run-time type information, as far as the screens need it.
class ScreenType {
public:
    ScreenType() {}
    virtual void _0() const;
};

class Screen {
public:
    virtual bool isType(const ScreenType* type) const;
    virtual const ScreenType* type() const;
    virtual ~Screen();
    virtual void _20();
    virtual void _28();
    virtual void _30();
    virtual void _38();
    virtual void _40();
    virtual ScreenLayout* layout();
    virtual void _50();
    virtual void _58();
    virtual int kind() const;
};
class RupeePanel {
public:
    virtual void _0();
    virtual void _1();
    virtual void _2();
    virtual void _3();
    virtual void _4();
    virtual void _5();
    virtual void _6();
    virtual void _7();
    virtual void _8();
    virtual ScreenLayout* layout();
    void refresh(bool visible, int rupees) {
        mIsVisible = visible;
        mRupees = rupees;
        layout()->mRoot->mFlags |= 1;
        mLabel.setText(0);
    }

    void finish() { mShown = mRupees; }  // no more counting

    char _008[0x88];
    RupeeLabel mLabel;  // 0x090
    char _091[0xc];
    uint8_t mState;     // 0x09d, 1: counting
    char _09e[0x24b];
    bool mIsVisible;    // 0x2e9
    int mRupees;        // 0x2ec
    char _2f0[8];
    float mShown;       // 0x2f8, the number on its way to mRupees
};

// An animation of a layout.
struct LayoutAnimation {
    uint16_t frameCount() const;  // 0x114c910
    bool isAtEnd() const { return mIsEnabled && mFrame == frameCount(); }

    char _00[0x20];
    float mFrame;     // 0x20
    bool mIsEnabled;  // 0x24
};

class Owner_0f7cb20;  // probably the TimerScreen itself

// The clock of a timed game.
struct TimerScreen : Screen {
    static const int KIND = 0x15;
    void setTime(int minutes, int seconds, int hundredths);  // 0x0f7d580

    char _0008[0x78];
    StateMachine<Owner_0f7cb20, 7> mState;  // 0x080
    char _state[0x268 - sizeof(StateMachine<Owner_0f7cb20, 7>)];
    LayoutAnimation* mCountIn;  // 0x2e8
};

struct HudScreen : Screen {
    void setHeartUpdateEnabled(bool enable) { mIsHeartUpdateEnabled = enable; }
    void setOpenMenuEnabled(bool enable) { mIsOpenMenuEnabled = enable; }
    void setRupeesVisible(bool visible) {
        _61cc = visible;
        mIsRupeesVisible = visible;
        mRupeePanel.mIsVisible = visible;
    }
    void refreshRupees(bool visible) {
        mIsRupeesVisible = visible;
        mRupeePanel.refresh(visible, mRupees);
    }

    char _0008[0x78];
    void setMapEnabled(bool on);  // 0x0ea99d0, a guess
    void playIn();   // 0x0eace10
    void playOut();  // 0x0eae340
    static void showTimer(int minutes, int seconds, int hundredths);  // 0x0eae110
    static void playTimerIn();                                        // 0x0ead450
    static void startTimer();                                         // 0x0eae020

    ScreenAnimator mAnimator;    // 0x0080
    char _0081[0x43ff];
    RupeePanel mRupeePanel;      // 0x4480
    char _4780[0x1a44];
    bool mIsHeartUpdateEnabled;  // 0x61c4
    int mRupees;                 // 0x61c8
    bool _61cc;
    bool mIsRupeesVisible;       // 0x61cd
    char _61ce[0x2fb];
    bool mIsOpenMenuEnabled;     // 0x64c9
};

struct Message;
struct DialogScreen : Screen {
    static const int KIND = 0x24;

    // What the box is doing; the numbers are not known further.
    struct State {
        void change(int state) noexcept;  // 0x0ef1010, throws nothing (seen in its callers)
        char _00[0xd];
        uint8_t mState;  // 0x0d
    };
    void close() {
        switch (mState.mState) {
        case 0:
        case 12:
        case 14: return;
        }
        if (!mIsKept) mState.change(12);
        else mState.change(14);
    }
    std::shared_ptr<event::UpdateTask> show(const Message& message, bool isClosedAfter);  // 0x0ef7340
    void cancel();  // 0x0ef1190

    char _0008[0x1258];
    State mState;     // 0x1260
    char _126e[0x8e6];
    uint8_t mResult;  // 0x1b54, the answer chosen last
    char _1b55[0x1c7];
    bool mIsKept;     // 0x1d1c
};

// The text of a message, ready to be shown (names are guesses).
struct Message {
    std::shared_ptr<void> mText;  // 0x00, type unknown
    int mIndex;                   // 0x10
};

class DialogManager : public Singleton<DialogManager> {
public:
    DialogManager();   // 0x0901310
    ~DialogManager();  // 0x0900a10
    Message findMessage(const ore::StringView& name);  // 0x0903250

    char _00[0x58];
    static std::unique_ptr<DialogManager> sInstance;  // 0x1cb2db8
};

event::ActionResult showItemGetMessage(const ore::StringView& itemSymbol);  // 0x08cf800

// Only tells the screens with a layout apart from others, whatever the wanted class is.
class LayoutScreenType : public ScreenType {};
inline const LayoutScreenType& layoutScreenType() {
    static const LayoutScreenType sType;  // 0x1cadf70
    return sType;
}
template <class T>
std::shared_ptr<T> screenCast(const std::shared_ptr<Screen>& screen) {
    Screen* object = screen.get();
    const LayoutScreenType& type = layoutScreenType();
    if (object != nullptr && object->isType(&type)) return std::shared_ptr<T>(screen, static_cast<T*>(object));
    return std::shared_ptr<T>();
}

// Ends when the screen is shown.
class ScreenOpening : public Waitable {
public:
    ScreenOpening() {}
    engine::SignalBase<void()>::State& ended() override { return mShown.mState; }
    bool isDone() override { return !mShown.isUsed(); }
    std::shared_ptr<Screen> screen() const { return mScreen; }

private:
    EndSignal mShown;                 // 0x08
    std::shared_ptr<Screen> mScreen;  // 0x60
};

// A screen with a layout, whatever its class (name is a guess).
struct LayoutScreen : Screen {};

class ScreenManager {
public:
    ScreenManager();   // 0x0ecc6e0
    ~ScreenManager();  // 0x0ec04b0
    static ScreenManager& instance() {
        static ScreenManager sInstance;  // 0x1c971c0
        return sInstance;
    }

    std::shared_ptr<ScreenOpening> open(int kind);  // 0x0ed9c00
    void close(int kind);                           // 0x0eda1b0
    void leaveSlot(const std::shared_ptr<LayoutScreen>& screen);  // 0x0ed0e00
    template <class T>
    LockedScreen<T> find() {
        for (const auto& screen : mScreens)
            if (screen->kind() == T::KIND) return LockedScreen<T>(screenCast<T>(screen));
        return LockedScreen<T>(nullptr);
    }
    template <class T>
    LockedScreen<T> find(int kind) {
        for (const auto& screen : mScreens)
            if (screen->kind() == kind) return LockedScreen<T>(screenCast<T>(screen));
        return LockedScreen<T>(nullptr);
    }

    char _000[0x950];
    std::list<std::shared_ptr<Screen>> mScreens;  // 0x950
    struct Opening {
        std::shared_ptr<ScreenOpening> mOpening;
        int mKind;
    };
    std::list<Opening> mOpenings;  // 0x968
    char _980[0x18];
    std::list<int> mClosing;  // 0x998, the kinds of the screens that go away
    char _9b0[0x38];
    // Something with numbered entries, one for each slot in use.
    struct Entries {
        void remove(int entry);  // 0x1121ee0
        char _0000[0x1f50];      // size unknown
    };
    struct Slot {
        void clear() { mKind = -1; }
        int mKind;   // the kind of the screen, -1: free
        int mEntry;  // 0x04
        char _008[0x408];
    };
    Entries mEntries;  // 0x9e8
    Slot mSlots[32];   // 0x2938
};

// A screen with messages and an answer, also used for amiibo (names are guesses).
// Explains the chamber dungeons.
struct TutorialScreen : Screen {
    static const int KIND = 0x28;
    bool show(int id);  // 0x0f334f0

    char _008[0x85];
    bool mIsOpen;  // 0x8d
};

// Asks the player to choose; the function gets the number of the answer. It is passed by value: only then does it keep a stack slot of its own.
void showChoice(const ore::StringView& accept, const ore::StringView& cancel, bool unknown,
                std::function<void(int)> onAnswer);  // 0x0f05350

struct MessageScreen : Screen {
    static const int KIND = 4;
    void setup(int index, int mode);  // 0x0f00ff0
    void setMessage(const Message& message);  // 0x0f010d0
    void start();                     // 0x0f01330
    void cancel();                    // 0x0f01490
    void ask(int kind) {
        if (mIsOpen) return;
        mKind = kind;
        _1253 = true;
        _1256 = 0;
        mPart.play(1, true);
    }

    struct Part { void play(int state, bool unknown); };  // 0x0efa150
    char _008[0x78];
    Part mPart;     // 0x80
    char _081[0xc];
    bool mIsOpen;   // 0x8d
    char _08e[0x11be];
    int mKind;      // 0x124c
    char _1250[3];
    bool _1253;
    char _1254[2];
    uint16_t _1256;
};
