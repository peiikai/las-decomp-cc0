// nn::atk::detail::StreamSoundFile: the head of the file "FSTM" (a stream sound: tracks, channels, places to jump to), its reader and its loader. The names are guesses, after older sound libraries.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
#include "sdk/atk_WaveSoundPlayer.h"
#include "sdk/atk_Stream.h"
namespace nn { namespace atk { namespace detail {
struct DspAdpcmLoopParam { AdpcmContext context; };
struct StreamSoundFile {
    enum { TypeId_InfoBlock = 0x4000, TypeId_SeekBlock = 0x4001, TypeId_DataBlock = 0x4002, TypeId_RegionBlock = 0x4003, TypeId_StreamSoundInfo = 0x4100, TypeId_TrackInfo = 0x4101, TypeId_ChannelInfo = 0x4102 };
    struct BlockHeader { u32 signature, size; };
    struct StreamSoundInfo {                                               // 0x50 bytes
        u8 encodeMethod; bool isLoop; u8 channelCount, regionCount; u32 sampleRate, loopStart, frameCount, blockCount, oneBlockBytes, oneBlockSamples, lastBlockBytes, lastBlockSamples, lastBlockPaddedBytes, sizeofSeekInfoAtom, seekInfoIntervalSamples;
        FileUtil::Reference sampleDataOffset; u16 regionInfoBytes, padding; FileUtil::Reference regionDataOffset; u32 originalLoopStart, originalLoopEnd, secretParameter;   // 0x30, 0x38, 0x3c, 0x44, 0x48, 0x4c
    };
    struct GlobalChannelIndexTable { u32 GetCount() const { return table.count; } u8 GetGlobalIndex(int index) const { return table.item[index]; } FileUtil::Table<u8> table; };
    struct TrackInfo { const GlobalChannelIndexTable& GetGlobalChannelIndexTable() const { return *static_cast<const GlobalChannelIndexTable*>(AddOffset(this, toGlobalChannelIndexTable.offset)); } u8 volume, pan, surroundPan, flags; FileUtil::Reference toGlobalChannelIndexTable; };
    struct DspAdpcmChannelInfo { WaveFile::AdpcmStart param; AdpcmContext loopParam; };   // 0x2c bytes
    struct ChannelInfo { const DspAdpcmChannelInfo* GetDspAdpcmChannelInfo() const; FileUtil::Reference toDetailChannelInfo; };   // 0x10fc8b0
    struct TrackInfoTable { const TrackInfo* GetTrackInfo(u32 index) const; FileUtil::ReferenceTable table; }; struct ChannelInfoTable { const ChannelInfo* GetChannelInfo(u32 index) const; FileUtil::ReferenceTable table; };   // 0x10fc810, 0x10fc860
    struct InfoBlockBody { const StreamSoundInfo* GetStreamSoundInfo() const; const TrackInfoTable* GetTrackInfoTable() const; const ChannelInfoTable* GetChannelInfoTable() const; FileUtil::Reference toStreamSoundInfo, toTrackInfoTable, toChannelInfoTable; };   // 0x10fc7a0, 0x10fc7d0, 0x10fc7f0
    struct InfoBlock { BlockHeader header; InfoBlockBody body; };
    struct FileHeader : FileUtil::BinaryFileHeader {
        bool HasSeekBlock() const; bool HasRegionBlock() const; u32 GetInfoBlockSize() const; u32 GetInfoBlockOffset() const; u32 GetSeekBlockOffset() const; u32 GetDataBlockOffset() const; u32 GetRegionBlockOffset() const;   // 0x10fc660, 0x10fc6b0, 0x10fc700 .. 0x10fc780
        const InfoBlock* GetInfoBlock() const { return static_cast<const InfoBlock*>(AddOffset(this, GetInfoBlockOffset())); }
        const FileUtil::ReferenceWithSize* GetReferenceBy(u16 typeId) const { for (int i = 0; i < dataBlocks; i++) { if (block[i].typeId == typeId) { return &block[i]; } } return nullptr; }
        FileUtil::ReferenceWithSize block[1];
    };
    struct RegionInfo { u32 startFrame, endFrame; AdpcmContext adpcmContext[16]; bool isEnabled; u8 padding; char name[64]; u8 reserved[0x100 - 0xaa]; };   // 0x100 bytes
};
class StreamSoundFileReader {                                              // 0x10 bytes
public:
    struct TrackInfo { TrackInfo() : volume(0), pan(0), channelCount(0), globalChannelIndex() {} u8 volume, pan, surroundPan, flags, channelCount, globalChannelIndex[2]; };   // 7 bytes
    StreamSoundFileReader(); void Initialize(const void* file); void Finalize() { header = nullptr; infoBlockBody = nullptr; }   // 0x10fcc90, 0x10fcca0
    static bool IsValidFileHeader(const void* file); bool IsTrackInfoAvailable() const; bool IsOriginalLoopAvailable() const; bool IsRegionIndexCheckAvailable() const;   // 0x10fcd30, 0x10fcd80, 0x10fcda0, 0x10fcdc0
    bool ReadStreamSoundInfo(StreamSoundFile::StreamSoundInfo* info) const; bool ReadStreamTrackInfo(TrackInfo* info, int index) const; bool ReadDspAdpcmChannelInfo(WaveFile::AdpcmStart* param, AdpcmContext* loopParam, int index) const;   // 0x10fcde0, 0x10fcef0, 0x10fcfb0
    bool IsAvailable() const { return header != nullptr; }
    u32 GetTrackCount() const { return infoBlockBody->GetTrackInfoTable()->table.count; } u32 GetChannelCount() const { return infoBlockBody->GetChannelInfoTable()->table.count; }
    u32 GetSeekBlockOffset() const { return header->HasSeekBlock() ? header->GetSeekBlockOffset() : 0; } u32 GetSampleDataOffset() const { return header->GetDataBlockOffset() + sizeof(StreamSoundFile::BlockHeader) + infoBlockBody->GetStreamSoundInfo()->sampleDataOffset.offset; }
    u32 GetRegionDataOffset() const { return header->HasRegionBlock() ? header->GetRegionBlockOffset() + infoBlockBody->GetStreamSoundInfo()->regionDataOffset.offset + sizeof(StreamSoundFile::BlockHeader) : 0; }
    const StreamSoundFile::FileHeader* header; const StreamSoundFile::InfoBlockBody* infoBlockBody;
};
class IRegionInfoReadable { public: virtual ~IRegionInfoReadable() {} virtual bool ReadRegionInfo(StreamSoundFile::RegionInfo* info, u32 index) const = 0; };
class StreamSoundFileLoader : public IRegionInfoReadable {                 // table 0x1c53c18, 0x20 bytes
public:
    StreamSoundFileLoader() : stream(nullptr), seekBlockOffset(0), regionDataOffset(0), regionInfoBytes(0) {} virtual ~StreamSoundFileLoader() {} void Initialize(fnd::Stream* p) { stream = p; seekBlockOffset = 0; regionDataOffset = 0; regionInfoBytes = 0; } void Finalize() { stream = nullptr; seekBlockOffset = 0; regionDataOffset = 0; regionInfoBytes = 0; } virtual bool ReadRegionInfo(StreamSoundFile::RegionInfo* info, u32 index) const;   // 0x10fcbc0
    bool LoadFileHeader(StreamSoundFileReader* reader, void* buffer, size_t size); bool ReadSeekBlockData(u16* yn1, u16* yn2, int blockIndex, int channelCount);   // 0x10fc8d0, 0x10fca70
    fnd::Stream* stream; u32 seekBlockOffset, regionDataOffset; u16 regionInfoBytes;   // 8, 0x10, 0x14, 0x18
};
} } }
