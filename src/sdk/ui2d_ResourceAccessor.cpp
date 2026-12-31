// level: O3 no-exceptions
// flags: -g
// nn::ui2d::ResourceAccessor: textures by the joined names of the parts around them. The names are guesses.
#include <string.h>
#include "sdk/ui2d.h"
namespace nn { namespace ui2d { namespace vg {
struct NameList { UNKNOWN(0, 0x50); const char* names[8]; int ownCount, sharedCount; };       // 0x90, 0x94
size_t GetJoinedNameSize(const NameList& list, int count); void JoinNames(char* out, size_t size, const NameList& list, int count);        // 0x11749c0, 0x1174a20
} } }
namespace nn { namespace ui2d {
// 0x116f400 _ZN2nn4ui2d16ResourceAccessor22AcquirePrefixedTextureEPciPNS_3gfx6DeviceEPKcS7_
const TextureInfo* ResourceAccessor::AcquirePrefixedTexture(char* outName, int outSize, gfx::Device* device, const char* prefix, const char* name) {
    if (prefix != nullptr) {
        const size_t prefixLength = strlen(prefix);
        if (prefixLength != 0) {
            const size_t length = strlen(name); char* full = static_cast<char*>(__builtin_alloca(prefixLength + length + 2));
            char* p = full; memcpy(p, prefix, prefixLength); p += prefixLength; *p++ = '%'; memcpy(p, name, length); p[length] = 0; name = full;
        }
    }
    const TextureInfo* texture = AcquireTexture(device, name); if (outName != nullptr) { strncpy(outName, name, outSize); outName[outSize - 1] = 0; } return texture;
}
// 0x116f500 _ZN2nn4ui2d16ResourceAccessor19AcquirePartsTextureEPciRKNS0_2vg8NameListEbPNS_3gfx6DeviceEPKc
const TextureInfo* ResourceAccessor::AcquirePartsTexture(char* outName, int outSize, const vg::NameList& parts, bool isShared, gfx::Device* device, const char* name) {
    char* prefix = nullptr; int count = 0; if (isShared) { count = parts.sharedCount; if (count > 0) { goto join; } } else { count = parts.ownCount; if (count > 0) { goto join; } } if (false) { join: const size_t size = vg::GetJoinedNameSize(parts, count); prefix = static_cast<char*>(__builtin_alloca(size)); vg::JoinNames(prefix, size, parts, count); }
    return AcquirePrefixedTexture(outName, outSize, device, prefix, name);
}
} }
