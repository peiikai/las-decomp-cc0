// Set-up of ObjTreasureBox: takes over what the map says (the name of the content and two numbers) and adds its model. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor_setup.h"
#include "engine/FixedString.h"

struct MapTexts {                                                   // the texts that the map names by number
    virtual ~MapTexts();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual const char* text(int number);                           // +0x50
};
struct Words {                                                      // std::string with run counts of its own
    size_t size() const { return mShort & 1 ? mSize : mShort >> 1; }
    const char* data() const { return mShort & 1 ? mData : &mShort2; }
    unsigned char mShort; char mShort2; size_t mSize; const char* mData;
};
const Words& textOf(const field::Option& option);                   // 0x0035c30
unsigned char readDone(void* what);                                          // 0x002bf00
template <int N> inline TextPart partOf(const field::Option& option, MapTexts* texts) {
    if (texts) {
        const char* text = texts->text(option.mValue);
        return TextPart(text, text ? strlen(text) : 0);
    }
    const Words& text = textOf(option);
    return TextPart(text.data(), text.size());
}
// ---- one number for each function
namespace field {
struct Kept47;
struct Ten47 { void* _0[8] = {}; std::shared_ptr<Kept47> mKept; };
TEXT(47, "Obj", "ObjTreasureBox")
struct TreasureBox47 : Self<47> {
    void setUp();
    std::shared_ptr<Held<47>> mPart;                                // 0x2a8
    char _2b8[0x10];
    engine::FixedString<0x20> mContent;                             // 0x2c8
    int mCount;                                                     // 0x2f0
    int _2f4;
    int mFlag;                                                      // 0x2f8
    unsigned char mOpen;                                                     // 0x2fc
    MapTexts*& texts() { return *reinterpret_cast<MapTexts**>(reinterpret_cast<char*>(this) + 0x240); }
    unsigned char kindOf(int i) const { return mOptions[i].mKind; }
    void* what() { return reinterpret_cast<char*>(this) + 0x260; }
};
// family 0x0c9efc0 _ZN5field13TreasureBox475setUpEv
USED void TreasureBox47::setUp() {
    std::shared_ptr<Self<47>> self = selfOf<Self<47>>(this->weak_from());
    const int kind = kindOf(1);
    MapTexts* texts = this->texts();
    if (kind == 5 || (kind == 4 && texts)) mContent.assign(partOf<47>(mOptions[1], texts));
    if (mOptions[2].isNumber()) mCount = mOptions[2].mValue;
    if (mOptions[3].isNumber()) mFlag = mOptions[3].mValue;
    mOpen = readDone(what());
    std::shared_ptr<Init<47>> init = addDeferredInit<47>(this, Name("DeferredInit", 12));
    mPart = addHere<47, Comp<47, Ten47>>(this, Text<47>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<47>>::end(Place<47>::loading(mPart.get()), Start<47>{self, init});
}
}
