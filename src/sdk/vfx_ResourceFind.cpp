// nn::vfx: finds textures of an effect resource by their number or name. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
namespace nn { namespace vfx {
void Warning(const char* format, ...);                                     // 0x1194070, empty in this build
struct TextureName { u64 guid; u32 next, pc; char name[1]; const TextureName* GetNext() const { return next != 0 ? reinterpret_cast<const TextureName*>(reinterpret_cast<const u8*>(this) + next) : nullptr; } };        // 0, 8, 0x10
class Resource {
public:
    bool FindTextureSlot(gfx::detail::DescriptorSlot* out, u64 guid) const; gfx::ResTexture* FindTexture(u64 guid) const;        // 0x119b480, 0x119bba0
    const TextureName* FindTextureName(u64 guid) const { for (const TextureName* n = textureNames; n != nullptr; n = n->GetNext()) { if (n->guid == guid) { return n; } } return nullptr; }
    u64 p0[21]; gfx::ResTextureFile* textureFile; const TextureName* textureNames; u8 pb8[0x3f0]; const Resource* sharedResource;        // 0xa8, 0xb0, 0x4a8
};
// 0x119b480 _ZNK2nn3vfx8Resource15FindTextureSlotEPNS_3gfx6detail14DescriptorSlotEm
bool Resource::FindTextureSlot(gfx::detail::DescriptorSlot* out, u64 guid) const {
    if (guid == ~0ul) { return false; }
    const char* missing = nullptr;
    if (textureFile != nullptr) {
        if (const TextureName* name = FindTextureName(guid)) {
            const int index = textureFile->container.dictionary->IndexOf(name->name);
            if (index != util::ResDic::Npos) { *out = textureFile->GetResTexture(index)->descriptorSlot; return true; }
            missing = name->name;
        }
    }
    if (sharedResource == nullptr) { return false; } if (sharedResource->FindTextureSlot(out, guid)) { return true; } Warning("Appointed Texture is not found from Resident Resource.\n");
    if (missing != nullptr) { Warning("The Texture which was not found is %s.\n", missing); }
    return false;
}
// 0x119bba0 _ZNK2nn3vfx8Resource11FindTextureEm
gfx::ResTexture* Resource::FindTexture(u64 guid) const {
    if (guid == ~0ul || textureFile == nullptr) { return nullptr; }
    if (const TextureName* name = FindTextureName(guid)) {
        const int index = textureFile->container.dictionary->IndexOf(name->name); if (index != util::ResDic::Npos) { return textureFile->GetResTexture(index); }
    }
    return nullptr;
}
struct Entry { u64 data[2]; };
struct EntryTable { const Entry* Find(const char* name) const; u64 p0; const Entry* entries; const util::ResDic* dic; };        // 0x119c830
// 0x119c830 _ZNK2nn3vfx10EntryTable4FindEPKc
const Entry* EntryTable::Find(const char* name) const { const int index = util::ResDic::FindIndex(dic, name); return index != util::ResDic::Npos ? &entries[index] : nullptr; }
} }  // namespace nn::vfx
