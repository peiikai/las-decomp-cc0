// The text of a text box, from UTF-8 (nn::ui2d::TextBox). Names of the functions are guesses.
// build: lto
#include <codecvt>
#include <cstring>
#include <locale>
#include <string>

namespace ui2d {
struct TextBox {
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25)
    V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33)
#undef V
    virtual void setWide(const char16_t* text, int start, int length);      // 0x110
    virtual void setUtf8(const char* text, int start, int length);  // 0x118
    char _8[0x117 - 8];
    bool mIsUtf8;                                                   // 0x117
    char _118[0x191 - 0x118];
    bool mChanged;                                                  // 0x191
    void setText(const char* text);
};
// family 0x10de6f0 _ZN4ui2d7TextBox7setTextEPKc
__attribute__((used)) void TextBox::setText(const char* text) {
    if (mIsUtf8) {
        int length = strlen(text);
        mChanged = true;
        setUtf8(text, 0, length);
    } else {
        std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> convert;
        std::u16string wide = convert.from_bytes(text);
        int length = std::char_traits<char16_t>::length(wide.c_str());
        mChanged = true;
        setWide(wide.c_str(), 0, length);
    }
}
__attribute__((used)) void otherUses(std::u16string* out, std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>& convert, const char* a, const char* b) { *out = convert.from_bytes(a, b); }
}
