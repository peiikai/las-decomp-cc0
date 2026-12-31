// Shows a text in the talk window, for callers with run counts of their own (N). Names are guesses.
#pragma once
#include <mutex>
#include "ui/After.h"
namespace talk {
template <int N> struct Tag {};
struct Entries { int mData; };
struct Texts {                                                      // one file with texts, guess
    struct Column { const int* mValues; long _8[2]; };
    char _0[0x18];
    const Column* mColumns;                                         // 0x18
    char _20[0x10];
    int mKindColumn;                                                // 0x30; -1: none
    int valueOf(int column, int row) const { return mColumns[column].mValues[row]; }
};
template <int N> struct TextFile { char _0[0x90]; const Texts* mTexts; };
template <int N> struct Text {                                      // a text of a file
    Text() : mRow(-1) {}
    Text(const Text&) = default;
    Text(Text&& o) : mFile(std::move(o.mFile)), mRow(o.mRow) { o.mRow = -1; }
    Text& operator=(Text&& o) {
        mFile = std::move(o.mFile);
        mRow = o.mRow;
        o.mRow = -1;
        return *this;
    }
    explicit operator bool() const { return bool(mFile); }
    int kind() const {
        const Texts* texts = mFile->mTexts;
        return texts->mKindColumn != -1 ? texts->valueOf(texts->mKindColumn, mRow) : -1;
    }
    std::shared_ptr<TextFile<N>> mFile;
    int mRow;                                                       // 0x10
};
template <int N> struct AllTexts {                                  // 0x58 bytes
    AllTexts();                                                     // 0x0901310
    ~AllTexts();                                                    // 0x0900a10
    static AllTexts& instance() {
        if (!sInstance) sInstance.reset(new AllTexts);
        return *sInstance;
    }
    void findInto(NOESCAPE Text<N>* out, const Name& name);
    MAKER Text<N> find(const Name& name) { Text<N> made; findInto(&made, name); return made; }          // 0x0903250
    char _0[0x58];
    static std::unique_ptr<AllTexts> sInstance;                     // 0x1cb2db8
};
template <int N> struct Talk : After<Tag<N>>::Ending {};
struct Window {
    char _0[0x1cb0];
    unsigned char mKinds[0x14];                                     // 0x1cb0
    char _1cc4[0x1d1c - 0x1cc4];
    bool mFast;                                                     // 0x1d1c
};
template <int N> struct Locked {                                    // Locked of ui/Later.h with run counts of its own
    Locked() = default;
    Locked(Locked&&) = default;
    virtual ~Locked() {}
    std::shared_ptr<Window> get() const { return mLayer; }
    std::unique_lock<std::recursive_mutex> mLock;                   // 0x08
    std::shared_ptr<Window> mLayer;                                 // 0x18
};
template <int N> struct Screens {
    Screens();                                                      // 0x0ecc6e0
    ~Screens();                                                     // 0x0ec04b0
    static Screens& instance() {
        static Screens screens;                                     // 0x1c971c0
        return screens;
    }
    char _0[0x980];
};
template <int N> void lockInto(NOESCAPE Locked<N>* out);
template <int N> MAKER Locked<N> lockWindow(Screens<N>&) { Locked<N> made; lockInto(&made); return made; }          // 0x0901050
template <int N> struct Owner : virtual Object {};
template <int N> void ownerInto(NOESCAPE std::shared_ptr<Owner<N>>* out, Object* p, void* counts);
template <int N> MAKER std::shared_ptr<Owner<N>> ownerOf(Object* p, void* counts) { std::shared_ptr<Owner<N>> made; ownerInto(&made, p, counts); return made; }
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Wait : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending { virtual void v2(); virtual void v3(); };
}
