// build: lto
// Writes formatted text into a fixed buffer, once for each buffer size and list of argument types. Names are guesses.
#include "lib/array_stream.h"

namespace per { struct Arguments; }
struct Format { const char* mText; size_t mLength; };


struct Writer { std::ostream* mStream; };
namespace per { void write(Writer& out, const char* text, size_t length, const Arguments& arguments); }

template <size_t N> struct FixedText {
    // No caller looks at the result; the compiler drops it when it links the program.
    __attribute__((noinline)) bool format(const Format& format, const per::Arguments& arguments) {
        ArrayStream stream(mText, N);
        Writer out = {&stream};
        per::write(out, format.mText, format.mLength, arguments);
        mLength = stream.mBuffer.size();
        return stream.good();
    }
    char mText[N];
    size_t mLength;
};
template <size_t N> __attribute__((used)) void formatTwice(FixedText<N>& a, const Format& format, const per::Arguments& x, const per::Arguments& y) {      // some callers
    a.format(format, x);
    a.format(format, y);
}
template void formatTwice(FixedText<3>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<4>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<8>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<16>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<24>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<31>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<32>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<64>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<128>&, const Format&, const per::Arguments&, const per::Arguments&);
template void formatTwice(FixedText<512>&, const Format&, const per::Arguments&, const per::Arguments&);
// family 0x0eba5d0 _ZN9FixedTextILm3EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x0f39620 _ZN9FixedTextILm4EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x0f2df90 _ZN9FixedTextILm8EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x00be330 _ZN9FixedTextILm16EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x0823800 _ZN9FixedTextILm24EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x0930bd0 _ZN9FixedTextILm31EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x0085a20 _ZN9FixedTextILm32EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x014b750 _ZN9FixedTextILm64EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x0823290 _ZN9FixedTextILm128EE6formatERK6FormatRKN3per9ArgumentsE
// family 0x090ab00 _ZN9FixedTextILm512EE6formatERK6FormatRKN3per9ArgumentsE
// OPEN (one exception block lies elsewhere): 0x0023f80 _ZN11ArrayStreamC1EPcm
// family 0x0024090 _ZN11ArrayStreamD2Ev
// family 0x0024120 _ZN11ArrayStreamD1Ev
// family 0x0024150 _ZN11ArrayStreamD0Ev
