// The content of a file that is loaded later: asks for it the first time. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace content {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct File : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending {};                       // a loaded file
template <int N> struct Content { virtual ~Content(); virtual void v2(); virtual void v3(); };
struct Base4 { virtual ~Base4(); virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); }; struct Base5 { virtual ~Base5(); };
template <int N> struct None : virtual Base4, virtual Base5, virtual Content<N> { virtual void v4(); virtual void v5(); };
template <int N> struct NoDelete { void operator()(None<N>*) const {} };
template <int N> void loadInto(NOESCAPE std::shared_ptr<Content<N>>* out, const Name& path);
template <int N> MAKER std::shared_ptr<Content<N>> load(const Name& path) { std::shared_ptr<Content<N>> made; loadInto(&made, path); return made; }                 // 0x0d76350
}
// ---- one number for each function
namespace content {
extern None<33> gNone33;                                            // 0x1cc6e40
struct Later33 {
    MAKER std::shared_ptr<Content<33>> get();
    char _0[0x1a];
    bool mStarted;                                                  // 0x1a, guess
    bool mFailed;                                                   // 0x1b, guess
    char _1c[4];
    char mPath[0x40];                                               // 0x20
    size_t mPathLength;                                             // 0x60
    char _68[0xa0 - 0x68];
    std::shared_ptr<File<33>> mFile;                                // 0xa0
    std::shared_ptr<Content<33>>* mContent;                         // 0xb0
};
struct Nothing33 { void operator()(Tag<33>) const; };
// family 0x0d75f50 _ZN7content7Later333getEv
MAKER std::shared_ptr<Content<33>> Later33::get() {
    if (!mStarted && !mFailed) {
        *mContent = load<33>(Name(mPath, mPathLength));
        After<Tag<33>>::end(mFile, Nothing33());
    } else if (!*mContent) {
        *mContent = std::shared_ptr<None<33>>(&gNone33, NoDelete<33>());
    }
    return *mContent;
}
USED void other33(Later33* a, Later33* b) { a->get(); b->get(); }
}
