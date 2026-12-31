// Opens the screen for a text or a question and hands it the texts when it is there. Names are guesses.
// build: lto
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "ui/Later.h"
#define USED __attribute__((used))
namespace ui {
struct Text {                                                       // guess: the text type of the event scripts with a copy constructor of its own
    Text(const Text& other) : mData(other.mData), mLength(other.mLength) {}
    const char* mData; size_t mLength;
};
template <int N> struct Answer {};                                  // what the player chose; the number only makes types
typedef std::function<void(Answer<0>)> Done;                        // copied by 0x0e6fd00
typedef std::function<void(Answer<1>)> Closed;                      // copied by 0x0f03b60
// What is done when the screen is there (lambdas in the game).
struct AskThree { std::shared_ptr<Opened> mOpened; Text a, b, c; int mKind; Done mDone; void operator()(Over) const; };
struct AskTwo { std::shared_ptr<Opened> mOpened; Text a, b; bool mKind; Done mDone; void operator()(Over) const; };
struct TellOne { std::shared_ptr<Opened> mOpened; Text a; Closed mClosed; void operator()(Over) const; };
struct TellTwo { std::shared_ptr<Opened> mOpened; Text a, b; Closed mClosed; void operator()(Over) const; };
struct TellMore { std::shared_ptr<Opened> mOpened; Text a, b; int mKind, mMore; Closed mClosed; void operator()(Over) const; };
struct TellThree { std::shared_ptr<Opened> mOpened; Text a, b, c; int mKind; Closed mClosed; void operator()(Over) const; };
USED void ask(const Text& a, const Text& b, const Text& c, const Done& done) {
    auto opened = Screens::instance().open(0x26);
    afterEnd(opened, AskThree{opened, a, b, c, 0, done});
}
USED void ask(const Text& a, const Text& b, const Done& done) {
    auto opened = Screens::instance().open(0x25);
    afterEnd(opened, AskTwo{opened, a, b, true, done});
}
USED void tell(const Text& a, const Closed& closed) {
    auto opened = Screens::instance().open(0x27);
    afterEnd(opened, TellOne{opened, a, closed});
}
USED void tell(const Text& a, const Text& b, const Closed& closed) {
    auto opened = Screens::instance().open(0x27);
    afterEnd(opened, TellTwo{opened, a, b, closed});
}
USED void tell(const Text& a, const Text& b, int more, const Closed& closed) {
    auto opened = Screens::instance().open(0x27);
    afterEnd(opened, TellMore{opened, a, b, 2, more, closed});
}
USED void tell(const Text& a, const Text& b, const Text& c, int kind, const Closed& closed) {
    auto opened = Screens::instance().open(0x27);
    afterEnd(opened, TellThree{opened, a, b, c, kind, closed});
}
}
// Not in the game: keeps the arguments of `open`.
USED void openAny2(Screens& screens, int kind) { screens.open(kind); }
// family 0x0e6fd70 _ZN2ui3askERKNS_4TextES2_S2_RKNSt3__18functionIFvNS_6AnswerILi0EEEEEE
// family 0x0f8f0e0 _ZN2ui3askERKNS_4TextES2_RKNSt3__18functionIFvNS_6AnswerILi0EEEEEE
// family 0x0f036b0 _ZN2ui4tellERKNS_4TextERKNSt3__18functionIFvNS_6AnswerILi1EEEEEE
// family 0x0f2f5b0 _ZN2ui4tellERKNS_4TextES2_RKNSt3__18functionIFvNS_6AnswerILi1EEEEEE
// family 0x0f05350 _ZN2ui4tellERKNS_4TextES2_iRKNSt3__18functionIFvNS_6AnswerILi1EEEEEE
// family 0x0f045a0 _ZN2ui4tellERKNS_4TextES2_S2_iRKNSt3__18functionIFvNS_6AnswerILi1EEEEEE
// family 0x0e6fd00 _ZNSt3__18functionIFvN2ui6AnswerILi0EEEEEC2ERKS5_
// family 0x0f03b60 _ZNSt3__18functionIFvN2ui6AnswerILi1EEEEEC2ERKS5_
// family 0x0e70260 _ZNSt3__18functionIFv4OverEEC2IN2ui8AskThreeEvEET_
// family 0x0f8f5b0 _ZNSt3__18functionIFv4OverEEC2IN2ui6AskTwoEvEET_
// family 0x0f03bd0 _ZNSt3__18functionIFv4OverEEC2IN2ui7TellOneEvEET_
// family 0x0f2fa80 _ZNSt3__18functionIFv4OverEEC2IN2ui7TellTwoEvEET_
// family 0x0f05820 _ZNSt3__18functionIFv4OverEEC2IN2ui8TellMoreEvEET_
// family 0x0f04a90 _ZNSt3__18functionIFv4OverEEC2IN2ui9TellThreeEvEET_
