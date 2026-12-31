// nn::atk::detail::SoundArchiveFile: the parts of the file that lists all sounds. The names follow older sound libraries of the same family.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk { namespace detail {
using namespace FileUtil;
inline const SoundArchiveFile::PatriciaTree::NodeData* SoundArchiveFile::PatriciaTree::GetNodeDataBy(const char* name, size_t length) const {
    if (rootIndex >= table.count) { return nullptr; }
    const Node* node = &table.item[rootIndex]; if (length == 0) { length = strlen(name); }
    while ((node->flags & Node::Flag_Leaf) == 0) {
        const int pos = node->bit >> 3, bit = node->bit & 7; u32 index;
        if (pos < static_cast<int>(length) && (name[pos] & (1 << (7 - bit)))) { index = node->rightIndex; } else { index = node->leftIndex; }
        node = &table.item[index];
    }
    return &node->data;
}
// 0x10ec070 _ZNK2nn3atk6detail16SoundArchiveFile10FileHeader18GetStringBlockSizeEv
u32 SoundArchiveFile::FileHeader::GetStringBlockSize() const { return GetReferenceBy(0x2000)->size; }
// 0x10ec0b0 _ZNK2nn3atk6detail16SoundArchiveFile10FileHeader16GetInfoBlockSizeEv
u32 SoundArchiveFile::FileHeader::GetInfoBlockSize() const { return GetReferenceBy(0x2001)->size; }
// 0x10ec0f0 _ZNK2nn3atk6detail16SoundArchiveFile10FileHeader20GetStringBlockOffsetEv
int SoundArchiveFile::FileHeader::GetStringBlockOffset() const { return GetReferenceBy(0x2000)->offset; }
// 0x10ec130 _ZNK2nn3atk6detail16SoundArchiveFile10FileHeader18GetInfoBlockOffsetEv
int SoundArchiveFile::FileHeader::GetInfoBlockOffset() const { return GetReferenceBy(0x2001)->offset; }
// 0x10ec170 _ZNK2nn3atk6detail16SoundArchiveFile10FileHeader18GetFileBlockOffsetEv
int SoundArchiveFile::FileHeader::GetFileBlockOffset() const { return GetReferenceBy(0x2002)->offset; }
// 0x10ec1b0 _ZNK2nn3atk6detail16SoundArchiveFile15StringBlockBody9GetStringEi
const char* SoundArchiveFile::StringBlockBody::GetString(s32 id) const {
    if (id == -1) { return nullptr; }
    const StringTable* table = GetStringTable(); if (table == nullptr) { return nullptr; }
    return table->GetString(id);
}
// 0x10ec1f0 _ZNK2nn3atk6detail16SoundArchiveFile15StringBlockBody9GetItemIdEiPKc
SoundArchive::ItemId SoundArchiveFile::StringBlockBody::GetItemId(int treeType, const char* name) const {
    const PatriciaTree* tree = GetPatriciaTree(treeType);
    const PatriciaTree::NodeData* data = tree->GetNodeDataBy(name); if (data == nullptr) { return SoundArchive::InvalidId; }
    if (strcmp(name, GetString(data->stringId)) == 0) { return data->itemId; }
    return SoundArchive::InvalidId;
}
// 0x10ec350 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody12GetSoundInfoEj
const SoundArchiveFile::SoundInfo* SoundArchiveFile::InfoBlockBody::GetSoundInfo(ItemId id) const { if (GetItemType(id) != SoundArchive::ItemType_Sound) { return nullptr; } const u32 index = GetItemIndex(id); if (index >= GetTable(0).count) {return nullptr; } return static_cast<const SoundInfo*>(GetTable(0).GetReferedItem(index)); }
// 0x10ec3a0 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody11GetBankInfoEj
const SoundArchiveFile::BankInfo* SoundArchiveFile::InfoBlockBody::GetBankInfo(ItemId id) const { if (GetItemType(id) != SoundArchive::ItemType_Bank) { return nullptr; } const u32 index = GetItemIndex(id); if (index >= GetTable(2).count) {return nullptr; } return static_cast<const BankInfo*>(GetTable(2).GetReferedItem(index)); }
// 0x10ec3f0 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody13GetPlayerInfoEj
const SoundArchiveFile::PlayerInfo* SoundArchiveFile::InfoBlockBody::GetPlayerInfo(ItemId id) const { if (GetItemType(id) != SoundArchive::ItemType_Player) { return nullptr; } const u32 index = GetItemIndex(id); if (index >= GetTable(5).count) {return nullptr; } return static_cast<const PlayerInfo*>(GetTable(5).GetReferedItem(index)); }
// 0x10ec440 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody27GetPlayerInfoReferenceTableEv
const ReferenceTable& SoundArchiveFile::InfoBlockBody::GetPlayerInfoReferenceTable() const { return GetTable(5); }
// 0x10ec450 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody17GetSoundGroupInfoEj
const SoundArchiveFile::SoundGroupInfo* SoundArchiveFile::InfoBlockBody::GetSoundGroupInfo(ItemId id) const { if (GetItemType(id) != SoundArchive::ItemType_SoundGroup) { return nullptr; } const u32 index = GetItemIndex(id); if (index >= GetTable(1).count) {return nullptr; } return static_cast<const SoundGroupInfo*>(GetTable(1).GetReferedItem(index)); }
// 0x10ec4a0 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody31GetSoundGroupInfoReferenceTableEv
const ReferenceTable& SoundArchiveFile::InfoBlockBody::GetSoundGroupInfoReferenceTable() const { return GetTable(1); }
// 0x10ec4b0 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody12GetGroupInfoEj
const SoundArchiveFile::GroupInfo* SoundArchiveFile::InfoBlockBody::GetGroupInfo(ItemId id) const { if (GetItemType(id) != SoundArchive::ItemType_Group) { return nullptr; } const u32 index = GetItemIndex(id); if (index >= GetTable(4).count) {return nullptr; } return static_cast<const GroupInfo*>(GetTable(4).GetReferedItem(index)); }
// 0x10ec500 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody18GetWaveArchiveInfoEj
const SoundArchiveFile::WaveArchiveInfo* SoundArchiveFile::InfoBlockBody::GetWaveArchiveInfo(ItemId id) const { if (GetItemType(id) != SoundArchive::ItemType_WaveArchive) { return nullptr; } const u32 index = GetItemIndex(id); if (index >= GetTable(3).count) {return nullptr; } return static_cast<const WaveArchiveInfo*>(GetTable(3).GetReferedItem(index)); }
// 0x10ec550 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody32GetWaveArchiveInfoReferenceTableEv
const ReferenceTable& SoundArchiveFile::InfoBlockBody::GetWaveArchiveInfoReferenceTable() const { return GetTable(3); }
// 0x10ec560 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody11GetFileInfoEj
const SoundArchiveFile::FileInfo* SoundArchiveFile::InfoBlockBody::GetFileInfo(u32 id) const { const u32 index = GetItemIndex(id); if (index >= GetTable(6).count) {return nullptr; } return static_cast<const FileInfo*>(GetTable(6).GetReferedItem(index)); }
// 0x10ec590 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody25GetFileInfoReferenceTableEv
const ReferenceTable& SoundArchiveFile::InfoBlockBody::GetFileInfoReferenceTable() const { return GetTable(6); }
// 0x10ec5a0 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody13GetItemFileIdEj
SoundArchive::FileId SoundArchiveFile::InfoBlockBody::GetItemFileId(ItemId id) const {
    switch (GetItemType(id)) {
    case SoundArchive::ItemType_Sound: { const SoundInfo* info = GetSoundInfo(id); if (info == nullptr) { break; } return info->fileId; }
    case SoundArchive::ItemType_SoundGroup: {
        const SoundGroupInfo* group = GetSoundGroupInfo(id); if (group == nullptr) { break; }
        const SoundInfo* info = GetSoundInfo(group->startId); if (info == nullptr) { break; } return info->fileId;
    }
    case SoundArchive::ItemType_Bank: { const BankInfo* info = GetBankInfo(id); if (info == nullptr) { break; } return info->fileId; }
    case SoundArchive::ItemType_WaveArchive: { const WaveArchiveInfo* info = GetWaveArchiveInfo(id); if (info == nullptr) { break; } return info->fileId; }
    case SoundArchive::ItemType_Group: { const GroupInfo* info = GetGroupInfo(id); if (info == nullptr) { break; } return info->fileId; }
    case SoundArchive::ItemType_Player: break;
    }
    return SoundArchive::InvalidId;
}
// 0x10ec790 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody21GetItemPrefetchFileIdEj
SoundArchive::FileId SoundArchiveFile::InfoBlockBody::GetItemPrefetchFileId(ItemId id) const {
    const SoundInfo* info = GetSoundInfo(id); if (info == nullptr) { return SoundArchive::InvalidId; }
    if (info->GetSoundType() != SoundArchive::SoundType_Stream) { return SoundArchive::InvalidId; }
    return info->GetStreamSoundInfo().prefetchFileId;
}
// 0x10ec810 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo12GetSoundTypeEv
SoundArchive::SoundType SoundArchiveFile::SoundInfo::GetSoundType() const {
    switch (toDetail.typeId) {
    case 0x2201: return SoundArchive::SoundType_Stream;
    case 0x2202: return SoundArchive::SoundType_Wave;
    case 0x2203: return SoundArchive::SoundType_Sequence;
    default: return SoundArchive::SoundType_Invalid;
    }
}
// 0x10ec840 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo18GetStreamSoundInfoEv
const SoundArchiveFile::StreamSoundInfo& SoundArchiveFile::SoundInfo::GetStreamSoundInfo() const { return *static_cast<const StreamSoundInfo*>(AddOffset(this, toDetail.offset)); }
// 0x10ec850 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody15GetItemStringIdEj
u32 SoundArchiveFile::InfoBlockBody::GetItemStringId(ItemId id) const {
    switch (GetItemType(id)) {
    case SoundArchive::ItemType_Sound: { const SoundInfo* info = GetSoundInfo(id); if (info == nullptr) { return SoundArchive::InvalidId; } u32 value; if (info->option.GetValue(0, &value)) { return value; } return SoundArchive::InvalidId; }
    case SoundArchive::ItemType_SoundGroup: { const SoundGroupInfo* info = GetSoundGroupInfo(id); if (info == nullptr) { return SoundArchive::InvalidId; } u32 value; if (info->option.GetValue(0, &value)) { return value; } return SoundArchive::InvalidId; }
    case SoundArchive::ItemType_Bank: { const BankInfo* info = GetBankInfo(id); if (info == nullptr) { return SoundArchive::InvalidId; } u32 value; if (info->option.GetValue(0, &value)) { return value; } return SoundArchive::InvalidId; }
    case SoundArchive::ItemType_Player: { const PlayerInfo* info = GetPlayerInfo(id); if (info == nullptr) { return SoundArchive::InvalidId; } u32 value; if (info->option.GetValue(0, &value)) { return value; } return SoundArchive::InvalidId; }
    case SoundArchive::ItemType_WaveArchive: { const WaveArchiveInfo* info = GetWaveArchiveInfo(id); if (info == nullptr) { return SoundArchive::InvalidId; } u32 value; if (info->option.GetValue(0, &value)) { return value; } return SoundArchive::InvalidId; }
    case SoundArchive::ItemType_Group: { const GroupInfo* info = GetGroupInfo(id); if (info == nullptr) { return SoundArchive::InvalidId; } u32 value; if (info->option.GetValue(0, &value)) { return value; } return SoundArchive::InvalidId; }
    default: return SoundArchive::InvalidId;
    }
}
// 0x10ecac0 _ZNK2nn3atk6detail16SoundArchiveFile13InfoBlockBody25GetSoundArchivePlayerInfoEv
const SoundArchiveFile::SoundArchivePlayerInfo* SoundArchiveFile::InfoBlockBody::GetSoundArchivePlayerInfo() const { return static_cast<const SoundArchivePlayerInfo*>(AddOffset(this, section[7].offset)); }
// 0x10ecad0 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo16GetWaveSoundInfoEv
const SoundArchiveFile::WaveSoundInfo& SoundArchiveFile::SoundInfo::GetWaveSoundInfo() const { return *static_cast<const WaveSoundInfo*>(AddOffset(this, toDetail.offset)); }
// 0x10ecae0 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo24GetAdvancedWaveSoundInfoEv
const SoundArchiveFile::AdvancedWaveSoundInfo& SoundArchiveFile::SoundInfo::GetAdvancedWaveSoundInfo() const { return *static_cast<const AdvancedWaveSoundInfo*>(AddOffset(this, toDetail.offset)); }
// 0x10ecaf0 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo20GetSequenceSoundInfoEv
const SoundArchiveFile::SequenceSoundInfo& SoundArchiveFile::SoundInfo::GetSequenceSoundInfo() const { return *static_cast<const SequenceSoundInfo*>(AddOffset(this, toDetail.offset)); }
// 0x10ecb00 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo14GetSound3DInfoEv
const SoundArchiveFile::Sound3DInfo* SoundArchiveFile::SoundInfo::GetSound3DInfo() const { u32 offset; if (!option.GetValue(8, &offset)) { return nullptr; } return static_cast<const Sound3DInfo*>(static_cast<const void*>(reinterpret_cast<const char*>(this) + offset)); }
// 0x10ecb70 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo10GetPanModeEv
int SoundArchiveFile::SoundInfo::GetPanMode() const { u32 value; if (!option.GetValue(1, &value)) { return 0; } return DevideBy8bit(value, 0); }
// 0x10ecb90 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo11GetPanCurveEv
int SoundArchiveFile::SoundInfo::GetPanCurve() const { u32 value; if (!option.GetValue(1, &value)) { return 0; } return DevideBy8bit(value, 1); }
// 0x10ecbb0 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo17GetSinglePlayTypeEv
int SoundArchiveFile::SoundInfo::GetSinglePlayType() const { u32 value; if (!option.GetValue(3, &value)) { return 0; } return DevideBy8bit(value, 0); }
// 0x10ecbe0 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo21GetSinglePlayDurationEv
u16 SoundArchiveFile::SoundInfo::GetSinglePlayDuration() const { u32 value; if (!option.GetValue(3, &value)) { return 0xffff; } return DevideBy16bit(value, 1); }
// 0x10ecc10 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo17GetPlayerPriorityEv
u8 SoundArchiveFile::SoundInfo::GetPlayerPriority() const { u32 value; if (!option.GetValue(2, &value)) { return 64; } return DevideBy8bit(value, 0); }
// 0x10ecc40 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo16GetActorPlayerIdEv
u8 SoundArchiveFile::SoundInfo::GetActorPlayerId() const { u32 value; if (!option.GetValue(2, &value)) { return 0; } return DevideBy8bit(value, 1); }
// 0x10ecc70 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo12GetUserParamEv
u32 SoundArchiveFile::SoundInfo::GetUserParam() const { u32 value; if (!option.GetValue(31, &value)) { return 0xffffffff; } return value; }
namespace { const int UserParamIndex[] = { 31, 30, 29, 28 }; }
// 0x10ecd90 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo13ReadUserParamEPji
bool SoundArchiveFile::SoundInfo::ReadUserParam(u32* value, int index) const { return option.GetValue(UserParamIndex[index], value); }
// 0x10ece00 _ZNK2nn3atk6detail16SoundArchiveFile9SoundInfo13IsFrontBypassEv
bool SoundArchiveFile::SoundInfo::IsFrontBypass() const { u32 value; if (!option.GetValue(17, &value)) { return false; } return (value & 1) != 0; }
// 0x10ecec0 _ZNK2nn3atk6detail16SoundArchiveFile15StreamSoundInfo17GetTrackInfoTableEv
const SoundArchiveFile::StreamTrackInfoTable* SoundArchiveFile::StreamSoundInfo::GetTrackInfoTable() const { if (toTrackInfoTable.typeId != 0x101) { return nullptr; } return static_cast<const StreamTrackInfoTable*>(AddOffset(this, toTrackInfoTable.offset)); }
// 0x10ecee0 _ZNK2nn3atk6detail16SoundArchiveFile15StreamSoundInfo12GetExtensionEv
const SoundArchiveFile::StreamSoundExtension* SoundArchiveFile::StreamSoundInfo::GetExtension() const { if (!toExtension.IsValidOffset()) { return nullptr; } if (toExtension.typeId != 0x2210) { return nullptr; } return static_cast<const StreamSoundExtension*>(AddOffset(this, toExtension.offset)); }
// 0x10ecf10 _ZNK2nn3atk6detail16SoundArchiveFile15StreamSoundInfo12GetSendValueEv
const SoundArchive::SendValue& SoundArchiveFile::StreamSoundInfo::GetSendValue() const { return *static_cast<const SoundArchive::SendValue*>(AddOffset(this, toSendValue.offset)); }
// 0x10ecf20 _ZNK2nn3atk6detail16SoundArchiveFile13WaveSoundInfo18GetChannelPriorityEv
u8 SoundArchiveFile::WaveSoundInfo::GetChannelPriority() const { u32 value; if (!option.GetValue(0, &value)) { return 64; } return DevideBy8bit(value, 0); }
// 0x10ecf40 _ZNK2nn3atk6detail16SoundArchiveFile13WaveSoundInfo23GetIsReleasePriorityFixEv
u8 SoundArchiveFile::WaveSoundInfo::GetIsReleasePriorityFix() const { u32 value; if (!option.GetValue(0, &value)) { return 0; } return DevideBy8bit(value, 1); }
// 0x10ecf60 _ZNK2nn3atk6detail16SoundArchiveFile17SequenceSoundInfo10GetBankIdsEPj
void SoundArchiveFile::SequenceSoundInfo::GetBankIds(u32* ids) const { const Table<u32>& table = GetBankIdTable(); for (u32 i = 0; i < SoundArchive::BankCount; i++) { if (i < table.count) { ids[i] = table.item[i]; } else { ids[i] = SoundArchive::InvalidId; } } }
// 0x10ed000 _ZNK2nn3atk6detail16SoundArchiveFile17SequenceSoundInfo14GetStartOffsetEv
u32 SoundArchiveFile::SequenceSoundInfo::GetStartOffset() const { u32 value; if (!option.GetValue(0, &value)) { return 0; } return value; }
// 0x10ed020 _ZNK2nn3atk6detail16SoundArchiveFile17SequenceSoundInfo18GetChannelPriorityEv
u8 SoundArchiveFile::SequenceSoundInfo::GetChannelPriority() const { u32 value; if (!option.GetValue(1, &value)) { return 64; } return DevideBy8bit(value, 0); }
// 0x10ed040 _ZNK2nn3atk6detail16SoundArchiveFile17SequenceSoundInfo20IsReleasePriorityFixEv
bool SoundArchiveFile::SequenceSoundInfo::IsReleasePriorityFix() const { u32 value; if (!option.GetValue(1, &value)) { return true; } return DevideBy8bit(value, 1) != 0; }
// 0x10ed070 _ZNK2nn3atk6detail16SoundArchiveFile10PlayerInfo17GetPlayerHeapSizeEv
u32 SoundArchiveFile::PlayerInfo::GetPlayerHeapSize() const { u32 value; if (!option.GetValue(1, &value)) { return 0; } return value; }
// 0x10ed090 _ZNK2nn3atk6detail16SoundArchiveFile15WaveArchiveInfo12GetWaveCountEv
u32 SoundArchiveFile::WaveArchiveInfo::GetWaveCount() const { u32 value; if (!option.GetValue(1, &value)) { return 0; } return value; }
// 0x10ed0b0 _ZNK2nn3atk6detail16SoundArchiveFile8FileInfo19GetFileLocationTypeEv
SoundArchiveFile::FileLocationType SoundArchiveFile::FileInfo::GetFileLocationType() const {
    switch (toLocation.typeId) {
    case 0x220c: return FileLocationType_Internal;
    case 0x220d: return FileLocationType_External;
    case 0: return FileLocationType_None;
    default: return FileLocationType_None;
    }
}
// 0x10ed0f0 _ZNK2nn3atk6detail16SoundArchiveFile8FileInfo19GetInternalFileInfoEv
const SoundArchiveFile::InternalFileInfo* SoundArchiveFile::FileInfo::GetInternalFileInfo() const { if (toLocation.typeId != 0x220c) { return nullptr; } return static_cast<const InternalFileInfo*>(AddOffset(this, toLocation.offset)); }
// 0x10ed120 _ZNK2nn3atk6detail16SoundArchiveFile8FileInfo19GetExternalFilePathEv
const char* SoundArchiveFile::FileInfo::GetExternalFilePath() const { if (toLocation.typeId != 0x220d) { return nullptr; } return static_cast<const char*>(AddOffset(this, toLocation.offset)); }
} } }
