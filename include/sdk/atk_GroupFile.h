// nn::atk::detail::GroupFile and its reader. The names follow older sound libraries of the same family.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk { namespace detail {
struct GroupFile {
    struct FileBlockBody {}; struct GroupItemInfo { const void* GetFileLocation(const FileBlockBody* body) const { if (toFile.offset == -1) { return nullptr; } return AddOffset(body, toFile.offset); } u32 fileId; FileUtil::ReferenceWithSize toFile; };
    struct GroupItemInfoEx { u32 itemId, loadFlag; };
    struct InfoBlockBody { const GroupItemInfo* GetGroupItemInfo(u32 index) const { return static_cast<const GroupItemInfo*>(table.GetReferedItem(index)); } FileUtil::ReferenceTable table; };
    struct InfoExBlockBody { u32 GetGroupItemInfoExCount() const { return table.count; } const GroupItemInfoEx* GetGroupItemInfoEx(u32 index) const { return static_cast<const GroupItemInfoEx*>(table.GetReferedItem(index)); } FileUtil::ReferenceTable table; };
    struct BlockHeader { u32 signature, size; }; struct InfoBlock { BlockHeader header; InfoBlockBody body; }; struct FileBlock { BlockHeader header; FileBlockBody body; }; struct InfoExBlock { BlockHeader header; InfoExBlockBody body; };
    struct FileHeader : FileUtil::BinaryFileHeader {
        const InfoBlock* GetInfoBlock() const; const FileBlock* GetFileBlock() const; const InfoExBlock* GetInfoExBlock() const;   // 0x10eb550, 0x10eb5b0, 0x10eb610
        const void* GetBlock(u16 typeId) const { for (u16 i = 0; i < dataBlocks; i++) { if (block[i].typeId == typeId) { return block[i].offset == 0 ? nullptr : AddOffset(this, block[i].offset); } } return nullptr; }
        FileUtil::ReferenceWithSize block[3];
    };
};
struct GroupItemLocationInfo { u32 fileId; const void* address; };
class GroupFileReader {                                                    // 0x18 bytes
public:
    explicit GroupFileReader(const void* file); bool ReadGroupItemLocationInfo(GroupItemLocationInfo* info, u32 index) const; u32 GetGroupItemExCount() const; bool ReadGroupItemInfoEx(GroupFile::GroupItemInfoEx* info, u32 index) const;   // 0x10eb390, 0x10eb470, 0x10eb4e0, 0x10eb500
    u32 GetGroupItemCount() const { return infoBlock->table.count; }
    const GroupFile::InfoBlockBody* infoBlock; const GroupFile::FileBlockBody* fileBlock; const GroupFile::InfoExBlockBody* infoExBlock;
};
} } }
