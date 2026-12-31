// nn::font::ResFont: a font made of a file.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font.h"
namespace nn { namespace font {
// The four letters at the start, the byte order, the version (4.0 to 4.x with a small part) and the sizes.
inline bool IsValidFontFile(const FontFileHeader* header) {
    if (header->signature != 0x544e4646) {
        char message[0x100]; const u32 s = header->signature;
        util::SNPrintf(message, sizeof(message), "Signature check failed ('%c%c%c%c' must be '%c%c%c%c').", s >> 24, (s >> 16) & 0xff, (s >> 8) & 0xff, s & 0xff, 'T', 'N', 'F', 'F'); return false;
    }
    if (header->byteOrder != static_cast<s16>(0xfeff)) return false;
    const u32 v = header->version; if ((v ^ 0x4000000) >= 0x1000000) return false; if ((v & 0xfe0000) != 0) return false;
    if (header->fileSize < 0x24) return false; if (header->blockCount < 2) return false;
    return true;
}
// OPEN 0x111cc90 _ZN2nn4font7ResFont11SetResourceEPNS_3gfx6detail6DeviceEPvPNS3_10MemoryPoolElm: 2 words, order of two zero registers
bool ResFont::SetResource(gfx::detail::Device* device, void* file, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size) {
    if (resource != nullptr) return false;
    FontFileHeader* header = static_cast<FontFileHeader*>(file); 
    if (!IsValidFontFile(header)) return false;
    u8* p = static_cast<u8*>(file) + header->headerSize; FontInformation* found = nullptr;
    for (int n = 0; n < header->blockCount; ++n) {
        FontBlockHeader* block = reinterpret_cast<FontBlockHeader*>(p);
        switch (block->signature) {
        case 0x464e4946: found = reinterpret_cast<FontInformation*>(p + 8); break;
        case 0x474e524b: case 0x48445743: case 0x50414d43: case 0x504c4754: case 0x52474c47: break;
        default: data = static_cast<u8*>(file); return false;
        }
        p += block->size;
    }
    data = static_cast<u8*>(file);
    if (found == nullptr) return false;
    ResFontBase::SetResource(file, found, static_cast<const FontKerningTable*>(FindBlock(file, 0x474e524b)), pool, offset, size);
    SetupTexture(device); return true;
}
// 0x111cf00 _ZNK2nn4font7ResFont18GetRuntimeTypeInfoEv
ResFont::~ResFont() {}
} }
