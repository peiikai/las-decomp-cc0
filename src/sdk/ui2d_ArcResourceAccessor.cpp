// nn::ui2d::ArcResourceAccessor: finds layouts, textures, fonts and shaders in an archive. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d_Arc.h"
namespace nn { namespace ui2d {
bool SetResTexture(ResTextureInfo* info, gfx::detail::Device* device, gfx::ResTexture* texture);        // 0x1174040
void InitializeShader(ShaderInfo* info, gfx::detail::Device* device, void* shader, const void* variations, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size, int count);         // 0x1174110
int FindVariation(const void* variations, int kind, size_t keyLength, const void* key);     // 0x1174120
namespace detail {
struct ResourceTypeName {
    ResourceTypeName(u32 type) { text[0] = static_cast<char>(type >> 24); text[1] = static_cast<char>(type >> 16); text[2] = static_cast<char>(type >> 8); text[3] = static_cast<char>(type); text[4] = 0; }
    char text[5];
};
static int FindArchiveEntry(ArcResourceAccessorPart* part, const char* root, u32 type, const char* name) {
    const ResourceTypeName kind(type); char path[255];
    if (root[0] == '.' && root[1] == 0) { util::SNPrintf(path, sizeof(path), "%s/%s", kind.text, name); } else { util::SNPrintf(path, sizeof(path), "%s/%s/%s", root, kind.text, name); }
    return part->extractor.ConvertPathToEntryId(path);
}
static void* GetArchiveResource(ArcResourceAccessorPart* part, const char* root, u32 type, const char* name, size_t* size) {
    const int id = FindArchiveEntry(part, root, type, name); if (id == -1) { return nullptr; }
    ArcExtractor::FileInfo info = {}; const void* p = part->extractor.GetFileFast(&info, id); if (size != nullptr) { *size = info.length; } return const_cast<void*>(p);
}
static void MakePath(char (&path)[255], const char* root, u32 type) {
    const ResourceTypeName kind(type);
    if (root[0] == '.' && root[1] == 0) { util::SNPrintf(path, sizeof(path), "%s/", kind.text); } else { util::SNPrintf(path, sizeof(path), "%s/%s/", root, kind.text); }
}
// 0x114fc20 _ZN2nn4ui2d6detail23ArcResourceAccessorPart15LoadTextureFileEPNS_3gfx6detail6DeviceE
void ArcResourceAccessorPart::LoadTextureFile(gfx::detail::Device* device) {
    if (textureFile != nullptr) { return; }
    void* resource = GetResource(rootPath, 'timg', "__Combined.bntx", nullptr); if (resource == nullptr) { return; }
    gfx::ResTextureFile* file = gfx::ResTextureFile::ResCast(resource); textureFile = file;
    if (file != nullptr && file->container.ownPool->state == 1) { return; }
    if (pool != nullptr) { const size_t base = reinterpret_cast<uintptr_t>(archive) - poolOffset; file->container.pool = pool; file->container.poolOffset = static_cast<u32>(reinterpret_cast<uintptr_t>(file->GetTextureData()) - base); return; }
    gfx::detail::MemoryPoolInfo info; info.flags = 0x21; info.SetMemory(file->GetTextureData(), reinterpret_cast<util::BinaryBlockHeader*>(file->container.data)->GetBlockSize() - 0x10);
    file->container.ownPool->Initialize(device, info); file->SetMemoryPool(file->container.ownPool, 0);
}
// 0x114fd90 _ZN2nn4ui2d6detail23ArcResourceAccessorPart11GetResourceEPKcjS4_Pm
void* ArcResourceAccessorPart::GetResource(const char* root, u32 type, const char* name, size_t* size) { return GetArchiveResource(this, root, type, name, size); }
// 0x114fe80 _ZN2nn4ui2d6detail23ArcResourceAccessorPart11LoadTextureEPNS0_14ResTextureInfoEPNS_3gfx6detail6DeviceEPKc
bool ArcResourceAccessorPart::LoadTexture(ResTextureInfo* info, gfx::detail::Device* device, const char* name) {
    LoadTextureFile(device);
    if (textureFile != nullptr) { const int index = textureFile->container.dictionary->IndexOf(name); if (index != util::ResDic::Npos) { if (gfx::ResTexture* texture = textureFile->GetResTexture(index)) { return SetResTexture(info, device, texture); } } }
    GetResource(rootPath, 'timg', name, nullptr); return false;
}
// 0x11500a0 _ZN2nn4ui2d6detail23ArcResourceAccessorPart8LoadFontEPNS_3gfx6detail6DeviceEPKc
font::Font* ArcResourceAccessorPart::LoadFont(gfx::detail::Device* device, const char* name) {
    void* resource = GetResource(rootPath, 'font', name, nullptr); if (resource == nullptr) { return nullptr; }
    font::ResFont* font = Layout::NewObj<font::ResFont>(); if (font == nullptr) { return nullptr; }
    if (!font->SetResource(device, resource, pool, static_cast<u8*>(resource) - static_cast<const u8*>(archive) + poolOffset, poolSize)) { font->~ResFont(); Layout::FreeMemory(font); return nullptr; }
    return font;
}
// 0x11501d0 _ZN2nn4ui2d6detail23ArcResourceAccessorPart10LoadShaderEPNS0_10ShaderInfoEPNS_3gfx6detail6DeviceEPKc
bool ArcResourceAccessorPart::LoadShader(ShaderInfo* info, gfx::detail::Device* device, const char* name) {
    char file[256]; util::SNPrintf(file, sizeof(file), "ArchiveShader-%s.bnsh", name);
    void* resource = GetResource(rootPath, 'bgsh', file, nullptr); if (resource == nullptr) { return false; }
    InitializeShader(info, device, resource, nullptr, nullptr, 0, 0, 3); return true;
}
// 0x11502e0 _ZN2nn4ui2d6detail23ArcResourceAccessorPart17LoadArchiveShaderEPNS0_10ShaderInfoEPNS_3gfx6detail6DeviceEimPKv
bool ArcResourceAccessorPart::LoadArchiveShader(ShaderInfo* info, gfx::detail::Device* device, int kind, size_t keyLength, const void* key) {
    void* shader = archiveShader; if (shader == nullptr) { shader = GetResource(rootPath, 'bgsh', "__ArchiveShader.bnsh", nullptr); archiveShader = shader; if (shader == nullptr) { return false; } }
    const VariationTable* table = variations; if (table == nullptr) { table = static_cast<const VariationTable*>(GetResource(rootPath, 'bgsh', "__ArchiveShader.bushvt", nullptr)); variations = table; if (table == nullptr) { return false; } }
    if (FindVariation(table, kind, keyLength, key) == -1) { return false; }
    InitializeShader(info, device, shader, table, pool, static_cast<u8*>(shader) - static_cast<const u8*>(archive) + poolOffset, poolSize, 3); return true;
}
// 0x11508f0 _ZN2nn4ui2d6detail23ArcResourceAccessorPart18EnumerateResourcesEPKcjPFvPKvmS4_PvES7_
void ArcResourceAccessorPart::EnumerateResources(const char* root, u32 type, Callback callback, void* user) {
    char path[255]; MakePath(path, root, type);
    int handle = 0; ArcExtractor::DirectoryEntry entry; entry.name[0] = 0;
    for (int id = 0; extractor.ReadEntry(&handle, &entry, 1) != 0; id = handle, entry.name[0] = 0) {
        if (strncmp(entry.name, path, strlen(path)) != 0) { continue; }
        ArcExtractor::FileInfo info = {}; const void* data = extractor.GetFileFast(&info, id); callback(data, info.length, entry.name, user);
    }
}
}
class ArcResourceAccessor : public ResourceAccessor {                      // table 0x1c5e8f8
public:
    virtual void V98(); virtual void Va0(); virtual void Va8(); virtual void Vb0(); virtual bool OnAttached();        // 0xb8
    bool Attach(void* archive, const char* root, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size);        // 0x1150730
    detail::ArcResourceAccessorPart part; void* archive; u64 pf8[6]; char rootPath[0x40];                      // 8, 0xf0, 0x128
};
// 0x1150730 _ZN2nn4ui2d19ArcResourceAccessor6AttachEPvPKcPNS_3gfx6detail10MemoryPoolElm
bool ArcResourceAccessor::Attach(void* archive, const char* root, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size) {
    if (!part.extractor.PrepareArchive(archive)) { return false; }
    util::Strlcpy(part.rootPath, root, 0x40); part.archive = archive; part.pool = pool; part.poolOffset = offset; part.poolSize = size; this->archive = archive;
    util::Strlcpy(rootPath, root, 0x40); return OnAttached();
}
} }  // namespace nn::ui2d
