// build: lto
// Writes numbers by a form like "X8": a letter and the number of digits. Names are guesses; the messages are the game's.
#include "lib/format.h"
#include <iomanip>
#include "lib/array_stream.h"
#include "lib/text_part.h"

__attribute__((noinline)) const char& at(const TextPart& text, size_t index) {                              // 0x25660
    if (size_t(int(text.mLength)) <= index) throw std::out_of_range("文字列が空であるか、またはインデックスが不正です.");
    if (!text.mText) throw std::domain_error("null 参照です.");
    return text.mText[index];
}

__attribute__((noinline)) TextPart TextPart::part(size_t from, size_t count) const {     // 0x25340
    if (count == size_t(-1)) count = mLength;
    if (mLength < from) throw std::out_of_range("バッファの範囲外を参照しようとしています.");
    if (!mText) throw std::domain_error("null 参照です.");
    count = std::min(mLength - from, count);
    return TextPart(mText + from, count);
}

// Writes a text, filled up to the width of the stream; a fixed width also cuts it.
__attribute__((noinline)) std::ostream& operator<<(std::ostream& out, const TextPart& text) {               // 0x25190
    std::ostream::sentry ready(out);
    if (ready) {
        char fill = out.fill();
        size_t width = out.width(), length = text.mLength;
        std::ios_base::fmtflags flags = out.flags();
        size_t pad = width - length;
        if (width > length) {
            if (flags & std::ios_base::right) for (size_t left = pad; left != 0; left--) out.put(fill);
            out.write(text.mText, text.mLength);
            if (flags & std::ios_base::left) for (size_t left = pad; left != 0; left--) out.put(fill);
        } else {
            const char* start = text.mText;
            size_t count = length;
            if (flags & std::ios_base::fixed) count = width;
            out.write(start, count);
        }
    }
    out.width(0);
    return out;
}

inline int readDigits(const TextPart& text) {
    const char* at = text.mText;
    const char* end = at + text.mLength;
    int sign = 1, number = 0;
    if (end - at >= 1 && *at == '-') { sign = -1; at++; }
    for (; at < end && *at >= '0' && *at <= '9'; at++) number = number * 10 + (*at - '0');
    return number * sign;
}

void writeValue(std::ostream& out, double value, const TextPart& form) {                                   // 0x25730
    if (form.mLength == 0) { out << value; return; }
    char text[0x80];
    ArrayStream stream(text, sizeof text);
    stream.imbue(out.getloc());
    if (form.mLength >= 2) stream.precision(readDigits(form.part(1)));
    switch (at(form, 0)) {
    case 'E': stream << std::scientific << std::uppercase << value << std::flush; out << TextPart(text); break;
    case 'e': stream << std::scientific << value << std::flush; out << TextPart(text); break;
    case 'F': case 'f': stream << std::fixed << value << std::flush; out << TextPart(text); break;
    case 'G': stream << std::uppercase << value << std::flush; out << TextPart(text); break;
    case 'g': stream << value << std::flush; out << TextPart(text); break;
    default: stream << value << std::flush; out << TextPart(text); break;
    }
}

template <class T> void writeWhole(std::ostream& out, T value, const TextPart& form) {
    if (form.mLength == 0) { out << value; return; }
    char text[0x80];
    ArrayStream stream(text, sizeof text);
    stream.imbue(out.getloc());
    int digits = 0;
    if (form.mLength >= 2) digits = readDigits(form.part(1));
    switch (at(form, 0)) {
    case 'C': case 'c': text[0] = char(value); text[1] = '\0'; out << TextPart(text); break;
    case 'D': case 'd': stream << std::setw(digits) << std::setfill('0') << value << std::flush; out << TextPart(text); break;
    case 'E': case 'e': case 'F': case 'f': writeValue(out, double(value), form); break;
    case 'G': case 'g': stream << std::setw(digits) << std::setfill('0') << value << std::flush; out << TextPart(text); break;
    case 'X': stream << std::setw(digits) << std::setfill('0') << std::hex << std::uppercase << value << std::flush; out << TextPart(text); break;
    case 'x': stream << std::setw(digits) << std::setfill('0') << std::hex << value << std::flush; out << TextPart(text); break;
    default: stream << std::setw(digits) << std::setfill('0') << value << std::flush; out << TextPart(text); break;
    }
}
template __attribute__((used)) void writeWhole(std::ostream&, int, const TextPart&);     // 0x86110
template __attribute__((used)) void writeWhole(std::ostream&, unsigned, const TextPart&);     // 0x245a0
template __attribute__((used)) void writeWhole(std::ostream&, long, const TextPart&);     // 0xc69c80
template __attribute__((used)) void writeWhole(std::ostream&, unsigned long, const TextPart&);     // 0xbf880
// Other users of the stream and the two helpers.
__attribute__((used)) bool writeShort(char* text, size_t size, int value) { ArrayStream stream(text, size); stream << value; return stream.good(); }
__attribute__((used)) char letter(const TextPart& text, size_t index) { return at(text, index); }
__attribute__((used)) TextPart TextPart::middle(size_t from, size_t count) const { return part(from, count); }
// family 0x0025660 _Z2atRK8TextPartm
// family 0x0025340 _ZNK8TextPart4partEmm
// family 0x0025190 _ZlsRNSt3__113basic_ostreamIcNS_11char_traitsIcEEEERK8TextPart
// OPEN, same instructions, but the cleanup block of the default case lies elsewhere: 0x0c69c80 writeWhole<long>
// OPEN (counts, and probably the same block): 0x00bf880 writeWhole<unsigned long>, 0x00245a0 <unsigned>, 0x0086110 <int>; 0x0025730 writeValue(double)
