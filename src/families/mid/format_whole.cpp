// build: lto ../lib/format_parse.cpp
// Writes a text with one parameter into a stream (lib/format.h), for the callers where the value is written in the function itself.
// The number stands for the caller's own type. Names are guesses.
#include "lib/format.h"

namespace per {
// A text with a buffer of its own, shorter than LongText.
struct ShortText {
    char mText[0x40];
    size_t mLength;                              // 0x40
};
inline void writeValue(std::ostream& out, const ShortText& value, const TextView& form) { ::writeValue(out, TextView::of(value.mText, value.mLength), form); }
using ::writeValue;
template <int N> inline void setWidthOf(std::ostream& out, int width) {
    if (width >= 0) out << std::right;
    else {
        out << std::left;
        width = -width;
    }
    out.width(width);
}
template <int N, class T> inline void writeArgumentOf(Writer& out, size_t index, int width, const char* form, size_t length, const T& value) {
    if (index == 0) {
        out.mStream->fill(' ');
        setWidthOf<N>(*out.mStream, width);
        writeValue(*out.mStream, value, TextView(form, length));
    } else writeArgument(out, index - 1, width, form, length);
}
template <int N, class T> void writeWhole(Writer& out, const char* text, size_t length, const T& value) {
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
                    writeArgumentOf<N>(out, index, width, form, formLength, value);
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
#define KEEP __attribute__((used))
template <int N, class T> KEEP void writeWholeTwice(Writer& out, const char* text, size_t length, const T& value) {
    writeWhole<N>(out, text, length, value);
    writeWhole<N>(out, text, length, value);
}
// family 0x85d80 _ZN3per10writeWholeILi1EiEEvR6WriterPKcmRKT0_
template void writeWholeTwice<1>(Writer&, const char*, size_t, const int&);
// family 0xbf4f0 _ZN3per10writeWholeILi2EmEEvR6WriterPKcmRKT0_
template void writeWholeTwice<2>(Writer&, const char*, size_t, const unsigned long&);
// family 0x827d10 _ZN3per10writeWholeILi3EjEEvR6WriterPKcmRKT0_
template void writeWholeTwice<3>(Writer&, const char*, size_t, const unsigned&);
// family 0x134670 _ZN3per10writeWholeILi4E8TextViewEEvR6WriterPKcmRKT0_
template void writeWholeTwice<4>(Writer&, const char*, size_t, const TextView&);
// family 0x493510 _ZN3per10writeWholeILi5EiEEvR6WriterPKcmRKT0_
template void writeWholeTwice<5>(Writer&, const char*, size_t, const int&);
// family 0x85be30 _ZN3per10writeWholeILi6ENS_9ShortTextEEEvR6WriterPKcmRKT0_
template void writeWholeTwice<6>(Writer&, const char*, size_t, const ShortText&);
// family 0x73d060 _ZN3per10writeWholeILi7EiEEvR6WriterPKcmRKT0_
template void writeWholeTwice<7>(Writer&, const char*, size_t, const int&);
// family 0x930c80 _ZN3per10writeWholeILi8EmEEvR6WriterPKcmRKT0_
template void writeWholeTwice<8>(Writer&, const char*, size_t, const unsigned long&);
// family 0x6eca20 _ZN3per10writeWholeILi9EhEEvR6WriterPKcmRKT0_
template void writeWholeTwice<9>(Writer&, const char*, size_t, const unsigned char&);
// family 0x8d4df0 _ZN3per10writeWholeILi10E8TextViewEEvR6WriterPKcmRKT0_
template void writeWholeTwice<10>(Writer&, const char*, size_t, const TextView&);
// The next four are another count: the empty text lies in front of the turned loop. The form is right, the counts are not known.
// OPEN: 0x014a7c0 _ZN3per10writeWholeILi11E8TextViewEEvR6WriterPKcmRKT0_
template void writeWholeTwice<11>(Writer&, const char*, size_t, const TextView&);
// OPEN: 0x0f49d60 _ZN3per10writeWholeILi12EhEEvR6WriterPKcmRKT0_
template void writeWholeTwice<12>(Writer&, const char*, size_t, const unsigned char&);
// OPEN: 0x0984e80 _ZN3per10writeWholeILi13EjEEvR6WriterPKcmRKT0_
template void writeWholeTwice<13>(Writer&, const char*, size_t, const unsigned&);
// OPEN: 0x0906660 _ZN3per10writeWholeILi14EtEEvR6WriterPKcmRKT0_
template void writeWholeTwice<14>(Writer&, const char*, size_t, const unsigned short&);
}
