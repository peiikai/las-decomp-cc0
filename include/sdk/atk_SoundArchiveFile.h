// nn::atk::detail: the file that lists all sounds (.bfsar), and its reader. The names follow older sound libraries of the same family.
#pragma once
#include "sdk/base.h"
namespace nn { namespace atk { namespace detail { namespace fnd { class FileStream; } } } }
namespace nn { namespace atk {
namespace detail {
template <class T> inline const void* AddOffset(const void* p, T offset) { return static_cast<const char*>(p) + offset; }
namespace FileUtil {
struct Reference { bool IsValidOffset() const { return offset != -1; } u16 typeId; u8 padding[2]; s32 offset; };
struct ReferenceWithSize : Reference { u32 size; };
template <class T, class Count = u32> struct Table { Count count; T item[1]; };
struct ReferenceTable : Table<Reference> {
    const void* GetReferedItem(u32 index) const { if (index >= count) { return nullptr; } return AddOffset(this, item[index].offset); }
    const void* GetReferedItem(u32 index, u16 typeId) const { if (index >= count || item[index].typeId != typeId) { return nullptr; } return AddOffset(this, item[index].offset); }
};
struct BitFlag {                                                           // which values follow; each is 32 bits
    u32 GetTrueCount(u32 bitNumber) const {
        bool isSet = false; u32 count = 0;
        for (u32 i = 0; i <= bitNumber; i++) { if (flag & (1u << i)) { count++; if (i == bitNumber) { isSet = true; } } }
        if (isSet) { return count; } return 0;
    }
    bool GetValue(u32 bitNumber, u32* value) const { const u32 count = GetTrueCount(bitNumber); if (count == 0) { return false; } *value = *static_cast<const u32*>(AddOffset(this, count * sizeof(u32))); return true; }
    u32 flag;
};
inline u8 DevideBy8bit(u32 value, int index) { return static_cast<u8>(value >> (8 * index)); }
inline u16 DevideBy16bit(u32 value, int index) { return static_cast<u16>(value >> (16 * index)); }
struct BinaryFileHeader { u32 signature; u16 byteOrder, headerSize; u32 version, fileSize; u16 dataBlocks, reserved; };   // 0x14 bytes
}
}
namespace detail { class SoundArchiveFileReader; class SoundArchiveParametersHook; }
class SoundArchive {                                                       // table 0x1c52e98, 0x2a0 bytes
public:
    typedef u32 ItemId; typedef u32 FileId; enum : u32 { InvalidId = 0xffffffff };
    enum { ItemType_Sound = 1, ItemType_SoundGroup, ItemType_Bank, ItemType_Player, ItemType_WaveArchive, ItemType_Group };
    enum SoundType { SoundType_Invalid, SoundType_Sequence, SoundType_Stream, SoundType_Wave };
    enum { BankCount = 4, StreamTrackCount = 8, UserParamCount = 4 };
    struct SoundInfo { FileId fileId; ItemId playerId; u8 actorPlayerId, playerPriority, volume, remoteFilter; int panMode, panCurve, singlePlayType; u16 singlePlayDuration; bool isFrontBypass; };   // 0, 4, 8..b, c, 10, 14, 18, 1a
    struct Sound3DInfo { u32 flags; float decayRatio; u8 decayCurve, dopplerFactor; };
    struct BankInfo { BankInfo() : fileId(InvalidId) {} FileId fileId; }; struct PlayerInfo { int playableSoundCount; u32 playerHeapSize; }; struct WaveArchiveInfo { WaveArchiveInfo() : fileId(InvalidId), isLoadIndividual(false) {} FileId fileId; u32 waveCount; bool isLoadIndividual; };
    struct SoundGroupInfo { SoundGroupInfo() : startId(InvalidId), endId(InvalidId), fileIdTable(nullptr) {} ItemId startId, endId; const detail::FileUtil::Table<u32>* fileIdTable; }; struct GroupInfo { GroupInfo() : fileId(InvalidId), fileSize(0) {} FileId fileId; u32 fileSize; };
    struct SequenceSoundInfo { SequenceSoundInfo() : startOffset(0), allocateTrackFlags(0), channelPriority(0), isReleasePriorityFix(false) { for (int i = 0; i < BankCount; i++) { bankIds[i] = InvalidId; } } u32 startOffset; ItemId bankIds[BankCount]; u32 allocateTrackFlags; u8 channelPriority; bool isReleasePriorityFix; };
    struct SendValue { u8 mainSend, fxSend[3]; };
    struct StreamTrackInfo {                                               // 14 bytes
        StreamTrackInfo() : volume(0), pan(0), span(0), mainSend(127), lpfFreq(64), biquadType(0), biquadValue(0), channelCount(0) { for (int i = 0; i < 2; i++) { globalChannelIndex[i] = -1; } for (int i = 0; i < 3; i++) { fxSend[i] = 0; } }
        u8 volume, pan, span, flags, mainSend, fxSend[3], lpfFreq, biquadType, biquadValue, channelCount; s8 globalChannelIndex[2];
    };
    struct StreamSoundInfo {                                               // 0x90 bytes, the last two values are not read
        StreamSoundInfo() : allocateTrackFlags(0), allocateChannelCount(0), pitch(1.0f), mainSend(127), streamFileType(0), decodeMode(0), prefetchFileId(InvalidId), p88(0), p8c(0) { for (int i = 0; i < 3; i++) { fxSend[i] = 0; } }
        u16 allocateTrackFlags, allocateChannelCount; float pitch; u8 mainSend, fxSend[3]; StreamTrackInfo trackInfo[StreamTrackCount]; int streamFileType, decodeMode; FileId prefetchFileId; u32 p88, p8c;
    };
    struct StreamSoundInfo2 { StreamSoundInfo2() : isLoop(false), loopStartFrame(0), loopEndFrame(0) {} bool isLoop; u32 loopStartFrame, loopEndFrame; };
    struct WaveSoundInfo { WaveSoundInfo() : allocateTrackCount(0), channelPriority(0), isReleasePriorityFix(false) {} u32 index, allocateTrackCount; u8 channelPriority; bool isReleasePriorityFix; }; struct AdvancedWaveSoundInfo { u32 waveSoundInfoIndex; };
    struct FileInfo { FileInfo() : fileSize(0xffffffff), offsetFromFileBlockHead(0xffffffff), externalFilePath(nullptr) {} u32 fileSize, offsetFromFileBlockHead; const char* externalFilePath; };
    struct SoundArchivePlayerInfo { int sequenceSoundCount, sequenceTrackCount, streamSoundCount, streamTrackCount, streamChannelCount, waveSoundCount, waveTrackCount, streamBufferTimes; bool isAdvancedWaveSoundEnabled; };
    enum { FilePathMax = 639 };
    SoundArchive(); virtual ~SoundArchive();
    virtual const void* GetFileAddress(FileId id) const = 0; virtual size_t GetRequiredStreamBufferSize() const = 0; virtual void FileAccessBegin() const {} virtual void FileAccessEnd() const {} virtual bool IsAddon() const { return false; }
    detail::SoundArchiveParametersHook* const& GetParametersHook() const { return hook; }
    bool IsAvailable() const; void Initialize(detail::SoundArchiveFileReader* reader); void Finalize();
    u32 GetPlayerCount() const; u32 GetWaveArchiveCount() const; u32 GetFileCount() const; const char* GetItemLabel(ItemId id) const; ItemId GetItemId(const char* name) const;
    FileId GetItemFileId(ItemId id) const; FileId GetItemPrefetchFileId(ItemId id) const; u32 GetSoundUserParam(ItemId id) const; bool ReadSoundUserParam(u32* value, ItemId id, int index) const; SoundType GetSoundType(ItemId id) const;
    bool ReadSoundInfo(SoundInfo* info, ItemId id) const; bool ReadSequenceSoundInfo(SequenceSoundInfo* info, ItemId id) const; bool ReadStreamSoundInfo(StreamSoundInfo* info, ItemId id) const; bool ReadStreamSoundInfo2(ItemId id, StreamSoundInfo2* info) const;
    bool ReadWaveSoundInfo(ItemId id, WaveSoundInfo* info) const; bool ReadAdvancedWaveSoundInfo(ItemId id, AdvancedWaveSoundInfo* info) const; bool ReadPlayerInfo(PlayerInfo* info, ItemId id) const; bool ReadSoundArchivePlayerInfo(SoundArchivePlayerInfo* info) const;
    bool ReadSound3DInfo(Sound3DInfo* info, ItemId id) const; bool ReadBankInfo(BankInfo* info, ItemId id) const; bool ReadWaveArchiveInfo(ItemId id, WaveArchiveInfo* info) const; bool ReadSoundGroupInfo(ItemId id, SoundGroupInfo* info) const;
    bool ReadGroupInfo(GroupInfo* info, ItemId id) const; bool ReadFileInfo(FileId id, FileInfo* info) const; const detail::FileUtil::Table<u32>* GetWaveArchiveIdTable(ItemId id) const;
    detail::fnd::FileStream* OpenFileStream(FileId id, void* buffer, size_t size, void* cacheBuffer, size_t cacheSize) const; const char* MakeExternalFilePath(const char* path, char* buffer, size_t size) const; void SetExternalFileRoot(const char* path);
protected:
    virtual detail::fnd::FileStream* OpenStream(void* buffer, size_t size, size_t begin, size_t length) const = 0;
    virtual detail::fnd::FileStream* OpenExtStream(void* buffer, size_t size, const char* path, void* cacheBuffer, size_t cacheSize) const = 0;
    detail::fnd::FileStream* OpenExternalStream(void* buffer, size_t size, const char* path, void* cacheBuffer, size_t cacheSize) const;
    detail::SoundArchiveFileReader* reader; detail::SoundArchiveParametersHook* hook; char externalFileRoot[FilePathMax]; int fileBlockOffset;   // 8, 0x10, 0x18, 0x298
};
namespace detail {
class SoundArchiveParametersHook {                                         // answers in place of the file, for tools
public:
    typedef SoundArchive::ItemId ItemId;
    void SetEnabled(bool value) { isEnabled = value; } SoundArchive::SoundType ReadSoundType(const char* label) { return isEnabled ? GetSoundType(label) : SoundArchive::SoundType_Invalid; } ItemId ReadItemId(const char* label) const { return isEnabled ? GetItemId(label) : SoundArchive::InvalidId; }
    SoundArchiveParametersHook() : isEnabled(false) {} virtual ~SoundArchiveParametersHook() {} virtual bool IsTargetItem(const char* label) = 0; bool IsEnabled() const { return isEnabled; }
    virtual const char* GetItemLabel(ItemId id) const = 0; virtual ItemId GetItemId(const char* name) const = 0; virtual SoundArchive::SoundType GetSoundType(const char* label) = 0;
    bool ReadSoundInfo(ItemId id, SoundArchive::SoundInfo* info) const { return isEnabled ? ReadSoundInfoImpl(id, info) : false; } bool ReadBankInfo(ItemId id, SoundArchive::BankInfo* info) const { return isEnabled ? ReadBankInfoImpl(id, info) : false; }
    bool ReadPlayerInfo(ItemId id, SoundArchive::PlayerInfo* info) const { return isEnabled ? ReadPlayerInfoImpl(id, info) : false; } bool ReadSoundGroupInfo(ItemId id, SoundArchive::SoundGroupInfo* info) const { return isEnabled ? ReadSoundGroupInfoImpl(id, info) : false; }
    bool ReadGroupInfo(ItemId id, SoundArchive::GroupInfo* info) const { return isEnabled ? ReadGroupInfoImpl(id, info) : false; } bool ReadWaveArchiveInfo(ItemId id, SoundArchive::WaveArchiveInfo* info) const { return isEnabled ? ReadWaveArchiveInfoImpl(id, info) : false; }
    bool ReadFileInfo(ItemId id, SoundArchive::FileInfo* info, int index) const { return isEnabled ? ReadFileInfoImpl(id, info, index) : false; } bool ReadSoundArchivePlayerInfo(SoundArchive::SoundArchivePlayerInfo* info) const { return isEnabled ? ReadSoundArchivePlayerInfoImpl(info) : false; }
    bool ReadSound3DInfo(ItemId id, SoundArchive::Sound3DInfo* info) const { return isEnabled ? ReadSound3DInfoImpl(id, info) : false; } bool ReadSequenceSoundInfo(ItemId id, SoundArchive::SequenceSoundInfo* info) const { return isEnabled ? ReadSequenceSoundInfoImpl(id, info) : false; }
    bool ReadStreamSoundInfo(ItemId id, SoundArchive::StreamSoundInfo* info) const { return isEnabled ? ReadStreamSoundInfoImpl(id, info) : false; } bool ReadStreamSoundInfo2(ItemId id, SoundArchive::StreamSoundInfo2* info) const { return isEnabled ? ReadStreamSoundInfo2Impl(id, info) : false; }
    bool ReadWaveSoundInfo(ItemId id, SoundArchive::WaveSoundInfo* info) const { return isEnabled ? ReadWaveSoundInfoImpl(id, info) : false; } bool ReadSoundUserParam(u32* value, ItemId id, int index) const { return isEnabled ? ReadSoundUserParamImpl(value, id, index) : false; }
    virtual bool ReadSoundInfoImpl(ItemId, SoundArchive::SoundInfo*) const = 0; virtual bool ReadBankInfoImpl(ItemId, SoundArchive::BankInfo*) const = 0; virtual bool ReadPlayerInfoImpl(ItemId, SoundArchive::PlayerInfo*) const = 0; virtual bool ReadSoundGroupInfoImpl(ItemId, SoundArchive::SoundGroupInfo*) const = 0;   // 0x30..0x48
    virtual bool ReadGroupInfoImpl(ItemId, SoundArchive::GroupInfo*) const = 0; virtual bool ReadWaveArchiveInfoImpl(ItemId, SoundArchive::WaveArchiveInfo*) const = 0; virtual bool ReadFileInfoImpl(ItemId, SoundArchive::FileInfo*, int) const = 0; virtual bool ReadSoundArchivePlayerInfoImpl(SoundArchive::SoundArchivePlayerInfo*) const = 0;   // 0x50..0x68
    virtual bool ReadSound3DInfoImpl(ItemId, SoundArchive::Sound3DInfo*) const = 0; virtual bool ReadSequenceSoundInfoImpl(ItemId, SoundArchive::SequenceSoundInfo*) const = 0; virtual bool ReadStreamSoundInfoImpl(ItemId, SoundArchive::StreamSoundInfo*) const = 0; virtual bool ReadStreamSoundInfo2Impl(ItemId, SoundArchive::StreamSoundInfo2*) const = 0;   // 0x70..0x88
    virtual bool ReadWaveSoundInfoImpl(ItemId, SoundArchive::WaveSoundInfo*) const = 0; virtual bool ReadSoundUserParamImpl(u32*, ItemId, int) const = 0; virtual u32 GetSoundUserParam(ItemId id, u32 value) const = 0;   // 0x90..0xa0
    bool isEnabled;                                                        // 8
};
}
namespace detail {
class SoundArchiveFile { public:
    typedef SoundArchive::ItemId ItemId;
    enum FileLocationType { FileLocationType_Internal, FileLocationType_External, FileLocationType_None };
    struct FileHeader : FileUtil::BinaryFileHeader {                           // the three blocks may come in any order
        u32 GetStringBlockSize() const; u32 GetInfoBlockSize() const; int GetStringBlockOffset() const; int GetInfoBlockOffset() const; int GetFileBlockOffset() const;
        const FileUtil::ReferenceWithSize* GetReferenceBy(u16 typeId) const { for (int i = 0; i < 3; i++) { if (block[i].typeId == typeId) { return &block[i]; } } return nullptr; }
        FileUtil::ReferenceWithSize block[3];                                  // 0x14
    };
    struct StringTable {
        struct Item : FileUtil::ReferenceWithSize {}; const char* GetString(s32 id) const { return static_cast<const char*>(AddOffset(this, table.item[id].offset)); } FileUtil::Table<Item> table;
    };
    struct PatriciaTree {
        struct NodeData { s32 stringId; ItemId itemId; }; struct Node { enum { Flag_Leaf = 1 }; u16 flags, bit; u32 leftIndex, rightIndex; NodeData data; };
        const NodeData* GetNodeDataBy(const char* name, size_t length = 0) const;
        u32 rootIndex; FileUtil::Table<Node> table;
    };
    struct StringBlockBody {
        enum { SectionType_StringTable, SectionType_PatriciaTree };
        const char* GetString(s32 id) const; ItemId GetItemId(int treeType, const char* name) const;
        const StringTable* GetStringTable() const { return static_cast<const StringTable*>(AddOffset(this, section[0].offset)); }
        const PatriciaTree* GetPatriciaTree(int type) const { if (type > 1) { return nullptr; } return static_cast<const PatriciaTree*>(AddOffset(this, section[static_cast<u32>(type)].offset)); }
        FileUtil::Reference section[2];
    };
    struct BankInfo { SoundArchive::FileId fileId; FileUtil::Reference toWaveArchiveTable; FileUtil::BitFlag option; const FileUtil::Table<u32>* GetWaveArchiveItemIdTable() const { return static_cast<const FileUtil::Table<u32>*>(AddOffset(this, toWaveArchiveTable.offset)); } };
    struct WaveArchiveInfo { u32 GetWaveCount() const; SoundArchive::FileId fileId; bool isLoadIndividual; u8 padding[3]; FileUtil::BitFlag option; };
    struct GroupInfo { SoundArchive::FileId fileId; FileUtil::BitFlag option; }; struct PlayerInfo { u32 GetPlayerHeapSize() const; int playableSoundCount; FileUtil::BitFlag option; };
    struct WaveSoundGroupInfo { const FileUtil::Table<u32>* GetWaveArchiveItemIdTable() const { return static_cast<const FileUtil::Table<u32>*>(AddOffset(this, toWaveArchiveTable.offset)); } FileUtil::Reference toWaveArchiveTable; };
    struct SoundGroupInfo { ItemId startId, endId; FileUtil::Reference toFileIdTable, toSub; FileUtil::BitFlag option; const WaveSoundGroupInfo* GetWaveSoundGroupInfo() const { return static_cast<const WaveSoundGroupInfo*>(AddOffset(this, toSub.offset)); }
        const FileUtil::Table<u32>* GetFileIdTable() const { return static_cast<const FileUtil::Table<u32>*>(AddOffset(this, toFileIdTable.offset)); } };
    struct SoundArchivePlayerInfo { u16 sequenceSoundCount, sequenceTrackCount, streamSoundCount, streamTrackCount, streamChannelCount, waveSoundCount, waveTrackCount; u8 streamBufferTimes, options; };
    struct InternalFileInfo { FileUtil::Reference toFile; u32 size; };
    struct FileInfo { FileLocationType GetFileLocationType() const; const InternalFileInfo* GetInternalFileInfo() const; const char* GetExternalFilePath() const; FileUtil::Reference toLocation; };
    struct StreamTrackInfo {
        struct ChannelTable { u32 count; u8 index[2]; }; const ChannelTable& GetChannelTable() const { return *static_cast<const ChannelTable*>(AddOffset(this, toChannelTable.offset)); }
        const SoundArchive::SendValue& GetSendValue() const { return *static_cast<const SoundArchive::SendValue*>(AddOffset(this, toSendValue.offset)); }
        u8 volume, pan, span, flags; FileUtil::Reference toChannelTable, toSendValue; u8 lpfFreq, biquadType, biquadValue;   // 0, 4, 0xc, 0x14
    };
    struct StreamTrackInfoTable { const StreamTrackInfo* GetTrackInfo(u32 index) const { return static_cast<const StreamTrackInfo*>(table.GetReferedItem(index, 0x220e)); } u32 GetTrackCount() const { return table.count; } FileUtil::ReferenceTable table; };
    struct StreamSoundExtension { u8 streamFileType, isLoop, decodeMode, padding; u32 loopStartFrame, loopEndFrame; };
    struct StreamSoundInfo { const StreamTrackInfoTable* GetTrackInfoTable() const; const StreamSoundExtension* GetExtension() const; const SoundArchive::SendValue& GetSendValue() const;
        u16 allocateTrackFlags, allocateChannelCount; FileUtil::Reference toTrackInfoTable; float pitch; FileUtil::Reference toSendValue, toExtension; SoundArchive::FileId prefetchFileId; };   // 0, 4, 0xc, 0x10, 0x18, 0x20
    struct WaveSoundInfo { u8 GetChannelPriority() const; u8 GetIsReleasePriorityFix() const; u32 index, allocateTrackCount; FileUtil::BitFlag option; };
    struct AdvancedWaveSoundInfo { u32 waveSoundInfoIndex; };
    struct SequenceSoundInfo { void GetBankIds(u32* ids) const; u32 GetStartOffset() const; u8 GetChannelPriority() const; bool IsReleasePriorityFix() const;
        const FileUtil::Table<u32>& GetBankIdTable() const { return *static_cast<const FileUtil::Table<u32>*>(AddOffset(this, toBankIdTable.offset)); } FileUtil::Reference toBankIdTable; u32 allocateTrackFlags; FileUtil::BitFlag option; };
    struct Sound3DInfo { u32 flags; float decayRatio; u8 decayCurve, dopplerFactor; };
    struct SoundInfo {
        SoundArchive::SoundType GetSoundType() const; const StreamSoundInfo& GetStreamSoundInfo() const; const WaveSoundInfo& GetWaveSoundInfo() const; const AdvancedWaveSoundInfo& GetAdvancedWaveSoundInfo() const; const SequenceSoundInfo& GetSequenceSoundInfo() const;
        const Sound3DInfo* GetSound3DInfo() const; int GetPanMode() const; int GetPanCurve() const; int GetSinglePlayType() const; u16 GetSinglePlayDuration() const;
        u8 GetPlayerPriority() const; u8 GetActorPlayerId() const; u32 GetUserParam() const; bool ReadUserParam(u32* value, int index) const; bool IsFrontBypass() const;
        SoundArchive::FileId fileId; ItemId playerId; u8 volume, remoteFilter; u8 padding[2]; FileUtil::Reference toDetail; FileUtil::BitFlag option;    // 0, 4, 8, 0xc, 0x14
    };
    struct InfoBlockBody {
        const SoundInfo* GetSoundInfo(ItemId id) const; const BankInfo* GetBankInfo(ItemId id) const; const PlayerInfo* GetPlayerInfo(ItemId id) const; const SoundGroupInfo* GetSoundGroupInfo(ItemId id) const;
        const GroupInfo* GetGroupInfo(ItemId id) const; const WaveArchiveInfo* GetWaveArchiveInfo(ItemId id) const; const FileInfo* GetFileInfo(u32 id) const;
        const FileUtil::ReferenceTable& GetPlayerInfoReferenceTable() const; const FileUtil::ReferenceTable& GetSoundGroupInfoReferenceTable() const; const FileUtil::ReferenceTable& GetWaveArchiveInfoReferenceTable() const; const FileUtil::ReferenceTable& GetFileInfoReferenceTable() const;
        SoundArchive::FileId GetItemFileId(ItemId id) const; SoundArchive::FileId GetItemPrefetchFileId(ItemId id) const; u32 GetItemStringId(ItemId id) const; const SoundArchivePlayerInfo* GetSoundArchivePlayerInfo() const;
        const FileUtil::ReferenceTable& GetTable(int i) const { return *static_cast<const FileUtil::ReferenceTable*>(AddOffset(this, section[i].offset)); }
        FileUtil::Reference section[8];                                        // sounds, sound groups, banks, wave archives, groups, players, files, player
    };
    struct BlockHeader { u32 kind, size; };
    struct StringBlock { BlockHeader header; StringBlockBody body; }; struct InfoBlock { BlockHeader header; InfoBlockBody body; };
};
inline u32 GetItemType(u32 id) { return id >> 24; }
inline u32 GetItemIndex(u32 id) { return id & 0xffffff; }
class SoundArchiveFileReader {
public:
    typedef SoundArchive::ItemId ItemId;
    SoundArchiveFileReader(); void Initialize(const void* file); void Finalize(); void SetStringBlock(const void* p); void SetInfoBlock(const void* p);
    ItemId GetItemId(const char* name) const; const char* GetItemLabel(ItemId id) const; SoundArchive::FileId GetItemFileId(ItemId id) const; SoundArchive::FileId GetItemPrefetchFileId(ItemId id) const;
    u32 GetPlayerCount() const; u32 GetWaveArchiveCount() const; u32 GetFileCount() const;
    bool ReadSoundInfo(ItemId id, SoundArchive::SoundInfo* info) const; bool ReadBankInfo(ItemId id, SoundArchive::BankInfo* info) const; bool ReadPlayerInfo(ItemId id, SoundArchive::PlayerInfo* info) const;
    bool ReadSoundGroupInfo(ItemId id, SoundArchive::SoundGroupInfo* info) const; bool ReadGroupInfo(ItemId id, SoundArchive::GroupInfo* info) const; bool ReadFileInfo(SoundArchive::FileId id, SoundArchive::FileInfo* info, int index = 0) const;
    bool ReadWaveArchiveInfo(ItemId id, SoundArchive::WaveArchiveInfo* info) const; bool ReadSoundArchivePlayerInfo(SoundArchive::SoundArchivePlayerInfo* info) const; bool ReadSound3DInfo(ItemId id, SoundArchive::Sound3DInfo* info) const;
    bool ReadSequenceSoundInfo(ItemId id, SoundArchive::SequenceSoundInfo* info) const; bool ReadStreamSoundInfo(ItemId id, SoundArchive::StreamSoundInfo* info) const; bool ReadStreamSoundInfo2(ItemId id, SoundArchive::StreamSoundInfo2* info) const;
    bool ReadWaveSoundInfo(ItemId id, SoundArchive::WaveSoundInfo* info) const; bool ReadAdvancedWaveSoundInfo(ItemId id, SoundArchive::AdvancedWaveSoundInfo* info) const;
    const FileUtil::Table<u32>* GetWaveArchiveIdTable(ItemId id) const; SoundArchive::SoundType GetSoundType(ItemId id) const; u32 GetSoundUserParam(ItemId id) const; bool ReadSoundUserParam(u32* value, ItemId id, int index) const;
    SoundArchiveFile::FileHeader header; const SoundArchiveFile::StringBlockBody* stringBlock; const SoundArchiveFile::InfoBlockBody* infoBlock;   // 0, 0x38, 0x40
};
}
} }
