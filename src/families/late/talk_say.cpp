// Shows a text in the talk window and goes on when it has been read. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/Messages.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace talk {
struct Shown31;                                                     // what the window gives back
struct Chain31 : virtual Base1, virtual Base2, virtual After<Tag<31>>::Ending {};
struct Result31 { virtual ~Result31(); };
struct Base3 { virtual ~Base3(); }; struct Base4 { virtual ~Base4(); };
struct Said31 : virtual Base1, virtual Base2, virtual After<Tag<31>>::Ending, virtual Base3, virtual Base4, virtual Result31 { virtual void v2(); };
void showInto31(NOESCAPE std::shared_ptr<Shown31>* out, Window* window, int kind, NOESCAPE const Text<31>& text, NOESCAPE const Text<31>& name);
MAKER std::shared_ptr<Shown31> show31(Window* window, int kind, const Text<31>& text, const Text<31>& name) { std::shared_ptr<Shown31> made; showInto31(&made, window, kind, text, name); return made; }       // 0x0ef73d0
typedef std::function<void(Shown31*)> Next31;
void thenInto31(NOESCAPE std::shared_ptr<Said31>* out, const std::shared_ptr<Shown31>& shown, const Next31& f);
MAKER std::shared_ptr<Said31> then31(const std::shared_ptr<Shown31>& shown, const Next31& f) { std::shared_ptr<Said31> made; thenInto31(&made, shown, f); return made; }                                      // 0x00f7760
struct Nothing31 { void operator()(Shown31*) const; };
inline std::shared_ptr<Shown31> start31(Window* window, const Text<31>& text, const Text<31>& name, int fast) {
    window->mFast = fast & 1;
    int kind = text.kind();
    return show31(window, unsigned(kind) < 0x14 ? window->mKinds[kind] : 0, text, name);
}
inline Locked<31> window31() { AllTexts<31>::instance(); return lockWindow<31>(Screens<31>::instance()); }
struct Speaker31 {
    MAKER std::shared_ptr<Result31> say(const Name& text, const Name& name, int fast);
    void* _0;
    Object* mOwner;                                                 // 0x08
    void* mOwnerCounts;                                             // 0x10
    char _18[0x50d - 0x18];
    unsigned char mCount;                                           // 0x50d
};
struct Then31 { std::shared_ptr<Owner<31>> mSelf; void operator()(Tag<31>) const; };
// family 0x00f6e00 _ZN4talk9Speaker313sayERK4NameS3_i
MAKER std::shared_ptr<Result31> Speaker31::say(const Name& text, const Name& name, int fast) {
    Text<31> first, second;
    std::shared_ptr<Owner<31>> self = ownerOf<31>(mOwner, mOwnerCounts);
    first = AllTexts<31>::instance().find(text);
    if (!first) return nullptr;
    if (name.size()) second = AllTexts<31>::instance().find(name);
    mCount++;
    Locked<31> window = window31();
    std::shared_ptr<Said31> said = then31(start31(window.get().get(), first, second, fast), Nothing31());
    After<Tag<31>>::end(said, Then31{self});
    return said;
}
USED void other31(Speaker31* a, Speaker31* b, const Name& t) { a->say(t, t, 1); b->say(t, t, 2); }
}
