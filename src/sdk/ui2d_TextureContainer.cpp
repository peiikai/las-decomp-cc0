// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the lists that hold the textures and the shaders of an accessor by name. The names are guesses.
#include <string.h>
#include "sdk/base.h"
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
struct TextureSlot { long value; };
class NamedTexture {                                                       // the interface of the texture classes
public:
    virtual void V0(); virtual ~NamedTexture(); virtual void Finalize(gfx::Device* device); virtual TextureSize GetSize() const; virtual void V28(); virtual void V30(); virtual void V38();
    virtual const void* GetTextureView() const;                            // 0x40
    bool IsRegistered() const { return slot.value != -1; }
    bool IsValid() const;
    TextureSlot slot; void* texture;
};
struct TextureRefLink { TextureRefLink() : texture(nullptr), isOwned(false) {} util::IntrusiveListNode link; char name[0x80]; NamedTexture* texture; bool isOwned; };
class TextureContainer : public util::IntrusiveList<TextureRefLink, 0> {
public:
    typedef void (*SlotCallback)(TextureSlot* slot, const void* view, void* data);
    void Finalize(gfx::Device* device);
    class ResTextureInfo* RegisterResTexture(const char* name); class RenderTarget* RegisterRenderTarget(const char* name, bool isOwned);      // 0x11734f0, 0x1173600
    void Unregister(NamedTexture* texture);
    void RegisterSlots(SlotCallback callback, void* data);
    void UnregisterSlots(SlotCallback callback, void* data);
    NamedTexture* Find(const char* name) const;
};
struct TargetLink { TargetLink() : texture(nullptr), isOwned(false) {} util::IntrusiveListNode link; char name[0x80]; NamedTexture* texture; bool isOwned; };
class TargetContainer : public util::IntrusiveList<TargetLink, 0> {        // the same once more, used by another class
public:
    void Finalize(gfx::Device* device);
    NamedTexture* Find(const char* name) const;
    void Register(const char* name, NamedTexture* texture, bool isOwned);
};
struct ShaderEntry { ShaderEntry() : file(nullptr), flags(0), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), p30(nullptr), p38(nullptr) {} void SetCodeType(u32 type); void SetSourceType(u32 type); void* file; u32 flags; void *p10, *p18, *p20, *p28, *p30, *p38; void Finalize(gfx::Device* device, bool isOwned); };                  // 0x1154950
struct ShaderRefLink { ShaderRefLink() {} util::IntrusiveListNode link; char name[8]; ShaderEntry shader; bool isShared; };
class ShaderContainer : public util::IntrusiveList<ShaderRefLink, 0> {
public:
    void Finalize(gfx::Device* device);
    ShaderEntry* Find(const char* name); ShaderEntry* Register(const char* name, bool isShared);
};
template <int Size> inline bool IsEqualName(const char* a, const char* b) { for (int i = 0; i < Size; ++i) { if (a[i] != b[i]) { return false; } if (a[i] == 0) { return true; } } return true; }
// 0x1173440 _ZN2nn4ui2d16TextureContainer8FinalizeEPNS_3gfx6DeviceE
void TextureContainer::Finalize(gfx::Device* device) {
    while (!empty()) { iterator it = begin(); if (it->isOwned) { it->texture->Finalize(device); } Layout::DeleteObj(it->texture); erase(it); Layout::FreeMemory(&*it); }
}
// 0x1173740 _ZN2nn4ui2d16TextureContainer10UnregisterEPNS0_12NamedTextureE
void TextureContainer::Unregister(NamedTexture* texture) {
    for (iterator it = begin(); it != end(); ++it) { if (it->texture == texture) { erase(it); Layout::FreeMemory(&*it); return; } }
}
// 0x1173790 _ZN2nn4ui2d16TextureContainer13RegisterSlotsEPFvPNS0_11TextureSlotEPKvPvES6_
void TextureContainer::RegisterSlots(SlotCallback callback, void* data) {
    for (iterator it = begin(); it != end(); ++it) { if (it->isOwned && !it->texture->IsRegistered()) { NamedTexture* t = it->texture; callback(&t->slot, t->GetTextureView(), data); } }
}
// 0x1173830 _ZN2nn4ui2d16TextureContainer15UnregisterSlotsEPFvPNS0_11TextureSlotEPKvPvES6_
void TextureContainer::UnregisterSlots(SlotCallback callback, void* data) {
    for (iterator it = begin(); it != end(); ++it) { if (it->isOwned && it->texture->IsRegistered()) { NamedTexture* t = it->texture; callback(&t->slot, t->GetTextureView(), data); it->texture->slot.value = -1; } }
}
// 0x11738c0 _ZNK2nn4ui2d16TextureContainer4FindEPKc
NamedTexture* TextureContainer::Find(const char* name) const {
    for (iterator it = begin(); it != end(); ++it) { if (IsEqualName<0x80>(name, it->name)) { return it->texture; } } return nullptr;
}
// 0x1173a60 _ZNK2nn4ui2d12NamedTexture7IsValidEv
bool NamedTexture::IsValid() const { if (texture == nullptr) { return false; } const TextureSize size = GetSize(); return size.width != 0 && size.height != 0; }
// 0x116f6b0 _ZN2nn4ui2d15ShaderContainer8FinalizeEPNS_3gfx6DeviceE
void ShaderContainer::Finalize(gfx::Device* device) { while (!empty()) { iterator it = begin(); it->shader.Finalize(device, !it->isShared); erase(it); Layout::FreeMemory(&*it); } }
// 0x116f8c0 _ZN2nn4ui2d15ShaderContainer4FindEPKc
ShaderEntry* ShaderContainer::Find(const char* name) { for (iterator it = begin(); it != end(); ++it) { if (IsEqualName<8>(name, it->name)) { return &it->shader; } } return nullptr; }
// 0x11522b0 _ZN2nn4ui2d15TargetContainer8FinalizeEPNS_3gfx6DeviceE
void TargetContainer::Finalize(gfx::Device* device) {
    while (!empty()) { iterator it = begin(); if (it->isOwned && it->texture != nullptr) { it->texture->Finalize(device); Layout::DeleteObj(it->texture); it->texture = nullptr; } erase(it); Layout::FreeMemory(&*it); }
}
// 0x1152360 _ZNK2nn4ui2d15TargetContainer4FindEPKc
NamedTexture* TargetContainer::Find(const char* name) const { for (iterator it = begin(); it != end(); ++it) { if (IsEqualName<0x80>(name, it->name)) { return it->texture; } } return nullptr; }
// 0x11523b0 _ZN2nn4ui2d15TargetContainer8RegisterEPKcPNS0_12NamedTextureEb
void TargetContainer::Register(const char* name, NamedTexture* texture, bool isOwned) {
    if (TargetLink* link = Layout::NewObj<TargetLink>()) { util::Strlcpy(link->name, name, sizeof(link->name)); link->texture = texture; link->isOwned = isOwned; push_back(*link); }
}
class ResTextureInfo : public TextureInfo { public: ResTextureInfo() : texture(nullptr) {} virtual ~ResTextureInfo(); void* texture; };       // table 0x1c853d8
// 0x11734f0 _ZN2nn4ui2d16TextureContainer18RegisterResTextureEPKc
ResTextureInfo* TextureContainer::RegisterResTexture(const char* name) {
    ResTextureInfo* texture = Layout::NewObj<ResTextureInfo>(); TextureRefLink* link = Layout::NewObj<TextureRefLink>(); if (link == nullptr) { return nullptr; }
    link->texture = reinterpret_cast<NamedTexture*>(texture); link->isOwned = true; link->name[0] = 0; util::Strlcpy(link->name, name, 0x80); push_back(*link); return texture;
}
// 0x1173600 _ZN2nn4ui2d16TextureContainer20RegisterRenderTargetEPKcb
RenderTarget* TextureContainer::RegisterRenderTarget(const char* name, bool isOwned) {
    RenderTarget* texture = Layout::NewObj<RenderTarget>(); TextureRefLink* link = Layout::NewObj<TextureRefLink>(); if (link == nullptr) { return nullptr; }
    link->texture = reinterpret_cast<NamedTexture*>(texture); link->isOwned = isOwned; link->name[0] = 0; util::Strlcpy(link->name, name, 0x80); push_back(*link); return texture;
}
template <int Size> inline void CopyName(char* out, const char* source) {
    int i = 0; for (; i < Size - 1 && source[i] != 0; ++i) { out[i] = source[i]; } out[i] = 0;
}
// 0x116f740 _ZN2nn4ui2d15ShaderContainer8RegisterEPKcb
ShaderEntry* ShaderContainer::Register(const char* name, bool isShared) {
    ShaderRefLink* link = Layout::NewObj<ShaderRefLink>(); if (link == nullptr) { return nullptr; }
    link->shader.SetCodeType(2); link->shader.SetSourceType(0); link->name[0] = 0; link->isShared = isShared; util::Strlcpy(link->name, name, 8); push_back(*link); return &link->shader;
}
} }  // namespace nn::ui2d
