// nn::font::Font: the base of the fonts and the readers of the character codes.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font.h"
namespace nn { namespace font {
Font::~Font() {}
// 0x111b7f0 _ZNK2nn4font4Font17GetCharStrmReaderEc
CharStrmReader Font::GetCharStrmReader(char) const {
    u32 (CharStrmReader::*read)() = nullptr;
    switch (GetCharacterCode()) { case 1: read = &CharStrmReader::ReadUtf8; break; case 2: read = &CharStrmReader::ReadSjis; break; case 3: read = &CharStrmReader::ReadCp1252; break; default: break; }
    return CharStrmReader(read);
}
// 0x111b8a0 _ZNK2nn4font4Font18GetRuntimeTypeInfoEv
// 0x111b9b0 _ZN2nn4font14CharStrmReader8ReadSjisEv
u32 CharStrmReader::ReadSjis() {
    const u8* p = reinterpret_cast<const u8*>(position); u32 code = p[0]; int size;
    if ((0x81 <= code && code < 0xa0) || (0xe0 <= code)) { code = code << 8 | p[1]; size = 2; } else size = 1;
    position += size; return code;
}
} }
