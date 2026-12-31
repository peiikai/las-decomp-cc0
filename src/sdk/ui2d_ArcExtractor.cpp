// nn::ui2d::detail::ArcExtractor: reads an archive that lies whole in memory. Structure names after the archive code of nw/sead.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d_Arc.h"
namespace nn { namespace ui2d { namespace detail {
static const u16 ArchiveVersion = 0x100;
// 0x1150f10 _ZN2nn4ui2d6detail12ArcExtractor14PrepareArchiveEPKv
bool ArcExtractor::PrepareArchive(const void* archive) {
    if (archive == nullptr) { return false; }
    const u8* data = static_cast<const u8*>(archive); header = static_cast<const ArchiveBlockHeader*>(archive);
    if (strncmp(header->signature, "SARC", 4) != 0) { return false; }
    endian = MarkToEndian(header->byteOrder);
    if (ToHost(endian, header->version) != ArchiveVersion) { return false; }
    if (ToHost(endian, header->headerSize) != sizeof(ArchiveBlockHeader)) { return false; }
    table = reinterpret_cast<const TableBlockHeader*>(data + sizeof(ArchiveBlockHeader));
    if (strncmp(table->signature, "SFAT", 4) != 0) { return false; }
    if (ToHost(endian, table->headerSize) != sizeof(TableBlockHeader)) { return false; }
    if (ToHost(endian, table->fileCount) > 0x3fff) { return false; }
    entryCount = static_cast<s16>(ToHost(endian, table->fileCount));
    entries = reinterpret_cast<const TableEntry*>(data + static_cast<s16>(ToHost(endian, header->headerSize)) + static_cast<s16>(ToHost(endian, table->headerSize)));
    const NameTableBlockHeader* names = reinterpret_cast<const NameTableBlockHeader*>(data + static_cast<s16>(ToHost(endian, header->headerSize)) + static_cast<s16>(ToHost(endian, table->headerSize)) + sizeof(TableEntry) * static_cast<s16>(ToHost(endian, table->fileCount)));
    if (strncmp(names->signature, "SFNT", 4) != 0) { return false; }
    if (ToHost(endian, names->headerSize) != sizeof(NameTableBlockHeader)) { return false; }
    nameTable = reinterpret_cast<const char*>(names) + sizeof(NameTableBlockHeader);
    if (static_cast<s32>(ToHost(endian, header->dataBlockOffset)) < nameTable - reinterpret_cast<const char*>(data)) { return false; }
    dataBlock = data + static_cast<s32>(ToHost(endian, header->dataBlockOffset)); return true;
}
// 0x1151210 _ZNK2nn4ui2d6detail12ArcExtractor11GetFileFastEPNS2_8FileInfoEi
const void* ArcExtractor::GetFileFast(FileInfo* info, int id) const {
    if (id < 0 || id >= entryCount) { return nullptr; }
    const u32 start = ToHost(endian, entries[id].dataStart);
    if (info != nullptr) { const u32 end = ToHost(endian, entries[id].dataEnd); if (start > end) { return nullptr; } info->start = start; info->length = end - start; }
    return dataBlock + start;
}
static u32 CalculateHash(const char* text, u32 key) { u32 hash = 0; for (int i = 0; text[i] != 0; ++i) { hash = hash * key + static_cast<u8>(text[i]); } return hash; }
static int BinarySearch(u32 hash, const TableEntry* entries, int start, int end, Endian endian) {
    for (;;) {
        const int middle = (start + end) / 2; const u32 at = ToHost(endian, entries[middle].hash);
        if (at == hash) { return middle; }
        if (at < hash) { if (start == middle) { return -1; } start = middle; } else { if (end == middle) { return -1; } end = middle; }
    }
}
// 0x1151290 _ZNK2nn4ui2d6detail12ArcExtractor20ConvertPathToEntryIdEPKc
int ArcExtractor::ConvertPathToEntryId(const char* path) const {
    const u32 hash = CalculateHash(path, ToHost(endian, table->hashKey));
    int id = BinarySearch(hash, entries, 0, entryCount, endian); if (id == -1) { return -1; }
    const u32 offset = ToHost(endian, entries[id].nameOffset); if (offset == 0) { return id; }
    for (id -= (offset >> 24) - 1; id < entryCount; ++id) {
        const TableEntry* entry = &entries[id]; if (ToHost(endian, entry->hash) != hash) { return -1; }
        const u32 name = ToHost(endian, entry->nameOffset); if (nameTable + (name & 0xffffff) > reinterpret_cast<const char*>(dataBlock)) { return -1; }
        if (strcmp(path, nameTable + (name & 0xffffff) * 4) == 0) { break; }
    }
    return id;
}
// 0x1151530 _ZNK2nn4ui2d6detail12ArcExtractor9ReadEntryEPiPNS2_14DirectoryEntryEi
int ArcExtractor::ReadEntry(int* handle, DirectoryEntry* out, int count) const {
    int read = 0;
    while (*handle + read < static_cast<s16>(ToHost(endian, table->fileCount)) && read < count) {
        const int id = *handle + read; const u32 offset = ToHost(endian, entries[id].nameOffset);
        if (offset == 0) { util::SNPrintf(out[read].name, sizeof(out[read].name), "%08x", ToHost(endian, entries[id].hash)); }
        else { const u32 name = offset & 0xffffff; if (nameTable + name > reinterpret_cast<const char*>(dataBlock)) { out[read].name[0] = 0; } else { util::Strlcpy(out[read].name, nameTable + name * 4, 256); } }
        ++read;
    }
    *handle += read; return read;
}
} } }  // namespace nn::ui2d::detail
