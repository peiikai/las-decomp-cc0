// Writes a text with parameters like "{0,-8:x}" into a stream. Names are guesses; the messages are the game's.
#pragma once
#include "actor/std.h"
#pragma GCC visibility pop
#include <cstring>
#include <istream>
#include <stdexcept>
#pragma GCC visibility push(hidden)

// A text of the game that is written like a view, with its text elsewhere.
struct LinkedText {
    char _0[0x10];
    const char* mText;                           // 0x10
    size_t mLength;                              // 0x18
};

struct TextView {
    TextView() : mText(nullptr), mLength(0) {}
    static TextView of(const char* text, size_t length) { TextView view; view.mText = text; view.mLength = length; return view; }   // no check
    explicit TextView(const LinkedText& text) : mText(text.mText), mLength(text.mLength) {}
    TextView(const char* text) : mText(text), mLength(text ? strlen(text) : 0) {}
    TextView(const char* text, size_t length) : mText(text), mLength(text ? length : 0) {}
    TextView(const char* from, const char* to) : mText(from), mLength(from ? to - from : 0) {}
    const char* begin() const { return mText; }
    const char* end() const { return mText + mLength; }
    const char* mText;
    size_t mLength;
};

// A class derived from the view (0x8f27e0); its own part is not known.
struct NameText : TextView {};

struct Writer { std::ostream* mStream; };

// Kinds of values in a data file, written by their names.
enum class ValueKind : unsigned char { U8, U16, U32, S8, S16, S32, F32, F64, String, List };
// Regions as bits.
enum class Regions : unsigned { None = 0, JP = 1, US = 2, EU = 4, CN = 8, TW = 0x10, KR = 0x20, All = 0x3f };

// The same with a buffer of its own.
struct LongText {
    char mText[0x108];
    size_t mLength;                              // 0x108
};

// How one argument is written, by its type; `form` is what stands after the colon.
void writeValue(std::ostream& out, const TextView& value, const TextView& form);         // 0x24a90
void writeValue(std::ostream& out, int value, const TextView& form);                     // 0x86110
void writeValue(std::ostream& out, unsigned value, const TextView& form = TextView());              // 0x245a0
void writeValue(std::ostream& out, long value, const TextView& form);                    // 0xc69c80
void writeValue(std::ostream& out, unsigned long value, const TextView& form);           // 0xbf880
void writeValue(std::ostream& out, ValueKind value, const TextView& form);               // 0x90af60
void writeValue(std::ostream& out, Regions value, const TextView& form);                 // 0x902330
inline void writeValue(std::ostream& out, unsigned short value, const TextView& form) { writeValue(out, unsigned(value), form); }
inline void writeValue(std::ostream& out, const char* value, const TextView& form = TextView()) { writeValue(out, TextView(value), form); }
inline void writeValue(std::ostream& out, unsigned char value, const TextView& form) { writeValue(out, unsigned(value), form); }
inline void writeValue(std::ostream& out, const LinkedText& value, const TextView& form) { writeValue(out, TextView(value), form); }
inline void writeValue(std::ostream& out, const LongText& value, const TextView& form) { writeValue(out, TextView::of(value.mText, value.mLength), form); }

size_t readIndex(const char*& at, const char* end);                                      // 0x24260
int readWidth(const char*& at, const char* end);
size_t readForm(char (&form)[64], const char*& at, const char* end);                    // 0x24370
void writeArgument(Writer& out, size_t index, int width, const char* form, size_t length);   // 0x24540: no argument is left
void flushText(Writer& out, const char* from, const char* to);
bool writeBrace(std::ostream& out, const char*& at, const char* end, char brace);
void writeClosing(std::ostream& out, const char*& at, const char* end);

// Sets the width to fill up to: negative for text on the left.
inline void setWidth(std::ostream& out, int width) {
    if (width >= 0) out << std::right;
    else {
        out << std::left;
        width = -width;
    }
    out.width(width);
}

template <class T, class... Rest> void writeArgument(Writer& out, size_t index, int width, const char* form, size_t length, const T& value, const Rest&... rest) {
    if (index == 0) {
        out.mStream->fill(' ');
        setWidth(*out.mStream, width);
        writeValue(*out.mStream, value, TextView(form, length));
    } else writeArgument(out, index - 1, width, form, length, rest...);
}

template <class... T> void write(Writer& out, const char* text, size_t length, const T&... values) {
    if (!out.mStream->good()) return;
    try {
        char form[64];
        const char* at = text;
        const char* end = text + length;
        const char* from = at;
        while (at < end) {
            if (*at == '{') {
                flushText(out, from, at);
                if (!writeBrace(*out.mStream, at, end, '{')) {
                    size_t index = readIndex(at, end);
                    int width = readWidth(at, end);
                    size_t formLength = readForm(form, at, end);
                    writeArgument(out, index, width, form, formLength, values...);
                }
                from = at;
            } else if (*at == '}') {
                flushText(out, from, at);
                writeClosing(*out.mStream, at, end);
                from = at;
            } else ++at;
        }
        flushText(out, from, at);
        out.mStream->flush();
    } catch (...) {
        out.mStream->flush();
    }
}

