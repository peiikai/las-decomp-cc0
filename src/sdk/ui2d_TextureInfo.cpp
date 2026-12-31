// nn::ui2d: a texture that comes from a resource, and the search for a shader variation. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
#include "sdk/gfx.h"
namespace nn { namespace ui2d {
class ResTextureInfo { public: virtual ~ResTextureInfo(); bool Set(gfx::detail::Device* device, gfx::ResTexture* texture); u64 p8; gfx::ResTexture* texture; };     // table 0x1c853d8
char* CopyString(const char* text);
// 0x1173ce0 _ZN2nn4ui2d22PlaceholderTextureInfoC2EPKc
PlaceholderTextureInfo::PlaceholderTextureInfo(const char* text) : name(nullptr) { name = CopyString(text); }
// 0x1173d20 _ZN2nn4ui2d22PlaceholderTextureInfo8FinalizeEPNS_3gfx6DeviceE
void PlaceholderTextureInfo::Finalize(gfx::Device*) { if (name != nullptr) { Layout::FreeMemory(name); name = nullptr; } }
struct VariationTable { struct Entry { int kind; u32 keyLength; u32 key[1]; }; u32 count; Entry entries[1]; static int Find(const VariationTable* table, int kind, size_t keyLength, const void* key); };
// OPEN 0x1174040 _ZN2nn4ui2d14ResTextureInfo3SetEPNS_3gfx6detail6DeviceEPNS2_10ResTextureE: 6 words, registers of the pool offset
bool ResTextureInfo::Set(gfx::detail::Device* device, gfx::ResTexture* resource) {
    texture = resource; if (resource->texture == nullptr || !resource->texture->IsInitialized()) { resource->Initialize(device);} return true;
}
// 0x1174120 _ZN2nn4ui2d14VariationTable4FindEPKS1_imPKv
int VariationTable::Find(const VariationTable* table, int kind, size_t keyLength, const void* key) {
    const u8* p = reinterpret_cast<const u8*>(table->entries); int index = 0;
    for (u32 i = 0; i < table->count; ++i, index += 3) {
        const Entry* e = reinterpret_cast<const Entry*>(p); const u32 length = e->keyLength; const u8* data = p + 8; const size_t size = sizeof(u32) * static_cast<size_t>(length);
        if (e->kind == kind && length == keyLength && memcmp(data, key, size) == 0) { return index; }
        p = data + size;
    }
    return -1;
}
} }  // namespace nn::ui2d
