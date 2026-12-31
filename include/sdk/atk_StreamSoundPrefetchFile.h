// nn::atk::detail::StreamSoundPrefetchFileHeader: the head of the file "FSTP": the first blocks of a stream sound, kept in memory. The names are guesses, after older sound libraries.
#pragma once
#include "sdk/atk_StreamSoundPlayer.h"
namespace nn { namespace atk { namespace detail {
struct StreamSoundPrefetchFile {
    enum { TypeId_PrefetchDataBlock = 0x4004 };
    struct PrefetchSample { const void* GetSampleAddress() const; u8 data[4]; };   // 0x11051d0
    struct PrefetchData { const PrefetchSample* GetPrefetchSample() const; u32 startFrame, size, reserved; FileUtil::Reference toPrefetchSample; };   // 0x11051c0, 0x14 bytes
    struct PrefetchDataBlockBody { const PrefetchData* GetPrefetchData(u32 index) const { return &item[index]; } u32 count; PrefetchData item[1]; };
    struct PrefetchDataBlock { StreamSoundFile::BlockHeader header; PrefetchDataBlockBody body; };
};
namespace driver {
struct StreamSoundPrefetchFileHeader : FileUtil::BinaryFileHeader {
    const StreamSoundFile::InfoBlock* GetInfoBlock() const; const StreamSoundPrefetchFile::PrefetchDataBlock* GetPrefetchDataBlock() const; bool HasRegionBlock() const; u32 GetRegionBlockOffset() const;   // 0x1105060, 0x11050b0, 0x1105110, 0x1105170
    const FileUtil::ReferenceWithSize* GetReferenceBy(u16 typeId) const { for (int i = 0; i < dataBlocks; i++) { if (block[i].typeId == typeId) { return &block[i]; } } return nullptr; }
    const void* GetBlock(u16 typeId) const { const FileUtil::ReferenceWithSize* reference = GetReferenceBy(typeId); if (reference == nullptr) { return nullptr; } if (reference->offset == 0) { return nullptr; } return AddOffset(this, reference->offset); }
    FileUtil::ReferenceWithSize block[1];
};
} } } }
