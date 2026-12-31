// The event (cutscene) of a boss as the boss itself sees it: it adds a "talker" as its child, creates the event and says what happens
// at each of its names. actor/Event.h has the event from the inside. Every boss has its own copies of these functions, so the types are
// in a namespace of the boss: `#define BOSS name` first. Names are guesses.
#pragma once
#include "actor/std.h"
#include <string.h>
#include <stdexcept>
#include "actor/Factory.h"
#include "actor/Birth.h"

void beforeClip();
#define NAME(S) Name(S, sizeof(S) - 1)

namespace per { namespace BOSS {
struct Boss; struct Event; struct Talker; struct Owner : Node { static const Type& type() { return TypeOf<Owner>::get(); } };
}}
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::BOSS::Owner>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // a copy for each boss
template <> __attribute__((noinline)) inline shared_ptr<per::BOSS::Event>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
}}
template <> __attribute__((noinline)) std::shared_ptr<per::BOSS::Owner> sharedFrom(const std::weak_ptr<Object>& p) { return dynamicPointerCast<per::BOSS::Owner>(std::shared_ptr<Object>(p)); }

namespace per { namespace BOSS {
struct ShortText {                                                  // a text with a fixed capacity
    ShortText(const char* s) : mText(), mLength(0) { assign(s, __builtin_strlen(s)); }
    void assign(const char* text, size_t length) {
        if (length >= sizeof mText) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, text, length);
        mText[mLength] = '\0';
    }
    operator Name() const { return Name(mText, mLength); }
    char mText[16];
    size_t mLength;
};

struct Called; struct Seen; struct Began;                                         // what the functions get, not known
typedef std::function<void(Event*)> OnEvent;
typedef std::function<void(Called&)> OnCall;
typedef std::function<void(Seen&)> OnSeen;
struct Event {
    void prepare(const std::shared_ptr<Owner>& actor, const Name& name, const Name& label, const std::shared_ptr<Talker>& talker);
    void prepare(const std::shared_ptr<Owner>& actor, const Name& name, const std::shared_ptr<Talker>& talker) { prepare(actor, name, name, talker); }
    void add(const Name& name, OnEvent onStart, OnEvent onEnd);               // by value: the copies do not share their places
    void setOnDead(OnCall f);
    void setOnSeen(OnSeen f);
    void open() noexcept(false);
};
void onSeen(Seen&);                                                 // 0x0899f40

// Talker is left open: with a known size the compiler joins two ways to the same member.
typedef std::function<void(Began&)> OnBegin;                       // void(int) in Event.h; the type keeps the counts apart
typedef std::function<bool(Began&)> Ask;
void ask(Talker* talker, Ask first, Ask second);                    // 0x0283c90

void appendTalkerInto(NOESCAPE std::shared_ptr<Talker>* out, Node* parent, const Name& name, const ShortText& label, const void* place, const void* more);
MAKER std::shared_ptr<Talker> appendTalker(Node* parent, const Name& name, const ShortText& label, const void* place, const void* more) {          // 0x0169bd0
    std::shared_ptr<Talker> made; beforeClip(); appendTalkerInto(&made, parent, name, label, place, more); return made;
}
void makeEventInto(NOESCAPE std::shared_ptr<Event>* out);
MAKER std::shared_ptr<Event> makeEvent() { std::shared_ptr<Event> made; beforeClip(); makeEventInto(&made); return made; }

// The function has other callers in the game. With one caller the compiler would put its arguments into the function.
__attribute__((used)) inline void appendOther(std::shared_ptr<Talker>& out, Node* parent, const Name& name, const ShortText& label, const void* place, const void* more) { out = appendTalker(parent, name, label, place, more); }

typedef const std::weak_ptr<Boss>& Me;
}}
#define CALL(F) [self](Event*) { F(self); }
