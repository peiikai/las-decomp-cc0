// nn::ui2d: reads the resources of a layout from an archive ("SARC"). Names after nw/sead; those of the members are guesses.
#pragma once
#include "sdk/ui2d.h"
#include "sdk/font.h"
namespace nn { namespace ui2d { struct ResTextureInfo; namespace detail {
enum Endian { Endian_Big, Endian_Little };
inline Endian MarkToEndian(u16 mark) { const u8* p = reinterpret_cast<const u8*>(&mark); if (p[0] == 0xff && p[1] == 0xfe) { return Endian_Little; } if (p[0] == 0xfe && p[1] == 0xff) { return Endian_Big; } return Endian_Little; }
inline u16 ToHost(Endian endian, u16 v) { return endian == Endian_Big ? static_cast<u16>(v >> 8 | v << 8) : v; }
inline u32 ToHost(Endian endian, u32 v) { return endian == Endian_Big ? __builtin_bswap32(v) : v; }
struct ArchiveBlockHeader { char signature[4]; u16 headerSize, byteOrder; u32 fileSize, dataBlockOffset; u16 version, reserved; };      // 0x14 bytes
struct TableBlockHeader { char signature[4]; u16 headerSize, fileCount; u32 hashKey; };                                                 // 0xc bytes
struct TableEntry { u32 hash, nameOffset, dataStart, dataEnd; };                                                                        // 0x10 bytes
struct NameTableBlockHeader { char signature[4]; u16 headerSize, reserved; };
class ArcExtractor {                                                       // 0x38 bytes
public:
    struct FileInfo { u32 start; int length; }; struct DirectoryEntry { char name[256]; };
    bool PrepareArchive(const void* archive); const void* GetFileFast(FileInfo* info, int id) const;       // 0x1150f10, 0x1151210
    int ConvertPathToEntryId(const char* path) const; int ReadEntry(int* handle, DirectoryEntry* out, int count) const;        // 0x1151290, 0x1151530
    const void* GetFile(const char* path, FileInfo* info) const { const int id = ConvertPathToEntryId(path); if (id == -1) { return nullptr; } return GetFileFast(info, id); }
    const ArchiveBlockHeader* header; const TableBlockHeader* table; const char* nameTable; const TableEntry* entries; int entryCount; const u8* dataBlock; Endian endian;        // 0, 8, 0x10, 0x18, 0x20, 0x28, 0x30
};
class ArcResourceAccessorPart {                                            // table 0x1c5e8d8, the part of an ArcResourceAccessor that does the work, a guess
public:
    ArcResourceAccessorPart(); virtual ~ArcResourceAccessorPart();
    void LoadTextureFile(gfx::detail::Device* device);                             // 0x114fc20
    void* GetResource(const char* root, u32 type, const char* name, size_t* size);          // 0x114fd90
    bool LoadTexture(ResTextureInfo* info, gfx::detail::Device* device, const char* name);      // 0x114fe80
    font::Font* LoadFont(gfx::detail::Device* device, const char* name);           // 0x11500a0
    bool LoadShader(ShaderInfo* info, gfx::detail::Device* device, const char* name);               // 0x11501d0
    bool LoadArchiveShader(ShaderInfo* info, gfx::detail::Device* device, int kind, size_t keyLength, const void* key);          // 0x11502e0
    typedef void (*Callback)(const void* data, size_t size, const char* name, void* user);
    void EnumerateResources(const char* root, u32 type, Callback callback, void* user);     // 0x11508f0
    void* FindResource(const char* path, size_t* size) { ArcExtractor::FileInfo info; const int id = extractor.ConvertPathToEntryId(path); if (id == -1) { return nullptr; } info.start = 0; info.length = 0; const void* p = extractor.GetFileFast(&info, id); if (size != nullptr) { *size = info.length; } return const_cast<void*>(p); }
    ArcExtractor extractor; char rootPath[0x40]; u64 textures[2], fonts[2], shaders[2];     // 8, 0x40, 0x80, 0x90, 0xa0
    gfx::ResTextureFile* textureFile; void* archiveShader; const struct VariationTable* variations; const void* archive; gfx::detail::MemoryPool* pool; ptrdiff_t poolOffset; size_t poolSize;       // 0xb0 ... 0xe0
};
} } }  // namespace nn::ui2d::detail
