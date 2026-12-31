// Parts of a screen: a layout file made with Nintendo's layout tool (nn::ui2d), and the code around it. Offsets are exact.
// The library's own names (Pane, TextBox, Layout, Animator) are known, the names of the game's classes are ours.
// Include "actor/std.h" first.
#pragma once
#include <string.h>
#include <stdexcept>
#include "util/StringView.h"

namespace nn { namespace font {
// The library's own type check: a chain of objects, one for each class.
struct RuntimeTypeInfo {
    explicit RuntimeTypeInfo(const RuntimeTypeInfo* parent) : mParent(parent) {}
    bool isDerivedFrom(const RuntimeTypeInfo* info) const {
        for (const RuntimeTypeInfo* self = this; self; self = self->mParent)
            if (self == info) return true;
        return false;
    }
    const RuntimeTypeInfo* mParent;
};
template <class T, class U> inline T* dynamicCast(U* object) {
    const RuntimeTypeInfo* info = T::typeInfo();
    if (object && object->runtimeTypeInfo()->isDerivedFrom(info)) return static_cast<T*>(object);
    return nullptr;
}
}
namespace ui2d {
struct Animator {                                   // plays one animation of a layout
    virtual ~Animator();                            // 0x00
    virtual void v10();
    virtual void v18();
    virtual void setEnabled(bool on);               // 0x20
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70();
    virtual void v78(); virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void playAuto(float speed);             // 0xc0, these names follow the order in the library, not proven
    virtual void playFromCurrent(int type, float speed);    // 0xc8
    virtual void stop(float frame);                 // 0xd0
    virtual void stopCurrent();                     // 0xd8
    virtual void stopAtStart();                     // 0xe0
    virtual void stopAtEnd();                       // 0xe8
    char _08[0x18];
    float mFrame;                                   // 0x20
};
struct Size { float width, height; };
struct Rectangle {
    Rectangle();
    Rectangle(const Rectangle& r);
    float left, top, right, bottom;
};
struct Pane {
    Rectangle rectangle() const;                    // 0x1166d50
    static const font::RuntimeTypeInfo* typeInfo() {
        static const font::RuntimeTypeInfo sInfo(nullptr);              // 0x1cc2c60
        return &sInfo;
    }
    virtual ~Pane();                                // 0x00
    virtual const font::RuntimeTypeInfo* runtimeTypeInfo() const;       // 0x10
    virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual Pane* findPaneByName(const char* name, bool recursive);     // 0x60
    void setVisible(bool on) { mFlags = on ? mFlags | 1 : mFlags & ~1; }
    void setPosition(float x, float y, float z) {
        mPosition[0] = x;
        mPosition[1] = y;
        mPosition[2] = z;
        mFlags |= 0x10;
    }
    char _08[0x28];
    float mPosition[3];                             // 0x30
    float mRotation[3];                             // 0x3c
    float mScale[2];                                // 0x48
    Size mSize;                                     // 0x50
    unsigned char mFlags;                           // 0x58, bit 0: visible, bit 4: position changed
};
struct TagProcessor { void* _00; char _08[0x110]; };    // turns the marks inside a text into pictures, colours and so on; size 0x118
struct TextBox : Pane {
    void setTagProcessor(TagProcessor* processor) {
        bool changed = mTagProcessor != processor;
        unsigned char bit = mIsChanged;
        bit |= changed;
        mIsChanged = bit;
        if (changed) mTagProcessor = processor;
    }
    static const font::RuntimeTypeInfo* typeInfo() {
        static const font::RuntimeTypeInfo sInfo(Pane::typeInfo());     // 0x1cc2c78
        return &sInfo;
    }
    char _5c[0x108 - 0x5c];
    TagProcessor* mTagProcessor;                    // 0x108
    int _110;
    unsigned short _114 : 2, mIsChanged : 1, _114b : 13;    // 0x114
};
struct Picture : Pane {
    static const font::RuntimeTypeInfo* typeInfo() {
        static const font::RuntimeTypeInfo sInfo(Pane::typeInfo());     // 0x1cc2d48
        return &sInfo;
    }
};
struct Layout {
    const void* findAnimation(const char* name);    // 0x1158e10, the animation's data in the layout file
    char _00[0x18];
    Pane* mRootPane;                                // 0x18
};
}}

namespace ui {
using ore::StringView;
struct Screen;                                      // guess: the loaded layout file with everything that belongs to it

struct PaneName {                                   // a name with a zero at its end, as the layout library wants it
    PaneName(const StringView& name) : mText(), mLength(0) {
        size_t length = name.mLength;
        if (!name.mData) length = 0;
        if (length >= sizeof(mText)) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, name.mData, length);
        mText[mLength] = '\0';
    }
    char mText[0x100];
    size_t mLength;
};

// Something inside a layout, together with a share in the layout it belongs to.
template <class T>
struct Handle {
    Handle() : mObject(nullptr) {}
    Handle(std::shared_ptr<Screen> screen, T* object) : mScreen(screen), mObject(object) {}
    Handle(Handle&& o) : mScreen(std::move(o.mScreen)), mObject(o.mObject) { o.mObject = nullptr; }
    Handle& operator=(Handle&& o) {
        mScreen = std::move(o.mScreen);
        mObject = o.mObject;
        o.mObject = nullptr;
        return *this;
    }
    T* operator->() const { return mObject; }
    std::shared_ptr<Screen> mScreen;                // 0x00
    T* mObject;                                     // 0x10
};
using Animation = Handle<nn::ui2d::Animator>;
using Pane = Handle<nn::ui2d::Pane>;
using Text = Handle<nn::ui2d::TextBox>;
using Picture = Handle<nn::ui2d::Picture>;

// A layout or a part of one. Size 0x78 in the game (constructor 0x0e591d0); every class made of it so far has an Animation or
// a pane at 0x78, so it is given here with 0x18 bytes more.
struct Part {
    virtual bool isKindOf(const void* type) const;  // 0x00
    virtual const void* getType() const;            // 0x08
    virtual ~Part();                                // 0x10, 0x18
    virtual void initialize();                      // 0x20, looks up what the class needs in its layout
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual std::shared_ptr<Screen> screen();       // 0x40, 0x0e5aee0
    virtual nn::ui2d::Layout* layout();             // 0x48, 0x0e5afc0
    virtual void v50();                             // 0x50, 0x0e5b050
    virtual Animation animation(const StringView& name);    // 0x58, 0x0e5b0f0
    virtual int v60();                              // 0x60

    void setVisible(bool on) { layout()->mRootPane->setVisible(on); }
    // Not every layout has every animation.
    bool tryAnimation(Animation& out, const char* name, size_t length) {
        if (!layout()->findAnimation(name)) return false;
        out = animation(StringView(name, length));
        return true;
    }
    template <size_t N> bool tryAnimation(Animation& out, const char (&name)[N]) { return tryAnimation(out, name, N - 1); }
    void attach(Part* parent, const StringView& name);      // 0x0f34470, takes a part of the parent's layout and initializes it

    char _08[0x20];
    Part* mParent;                                  // 0x28
    char _30[0x60];
};

// Looks for a pane of a kind by its name in the layout of a part.
template <class T>
__attribute__((noinline)) Handle<T> find(Part* part, const StringView& name) {
    PaneName text(name);
    T* pane = nn::font::dynamicCast<T>(part->layout()->mRootPane->findPaneByName(text.mText, true));
    std::shared_ptr<Screen> screen = part->screen();
    return Handle<T>(std::move(screen), pane);
}
inline Text text(Part* part, const StringView& name) { return find<nn::ui2d::TextBox>(part, name); }          // 0x0e68ef0
inline Pane pane(Part* part, const StringView& name) { return find<nn::ui2d::Pane>(part, name); }             // 0x0e7ff40
inline Picture picture(Part* part, const StringView& name) { return find<nn::ui2d::Picture>(part, name); }    // 0x0eac7f0
void setMessage(Text& text, const StringView& label);       // 0x0f8c980, shows a message of the game by its label
}  // namespace ui
