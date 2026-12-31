// nn::atk::detail::SoundArchiveFileReader: hands out what the file that lists all sounds says about each of them. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk { namespace detail {
using namespace FileUtil;
namespace { const u32 VersionSendValue = 0x20100, VersionPrefetch = 0x20200; }
// 0x10ed150 _ZN2nn3atk6detail22SoundArchiveFileReaderC2Ev
SoundArchiveFileReader::SoundArchiveFileReader() : stringBlock(nullptr), infoBlock(nullptr) {}
namespace {
bool IsValidFileHeader(const void* file) {
    const BinaryFileHeader& header = *static_cast<const BinaryFileHeader*>(file);
    if (header.signature != 0x52415346) { return false; }
    if (header.byteOrder != 0xfeff) { return false; }
    if (0x10000 <= header.version && header.version <= 0x20500) { return true; }
    return false;
}
}
// 0x10ed160 _ZN2nn3atk6detail22SoundArchiveFileReader10InitializeEPKv
void SoundArchiveFileReader::Initialize(const void* file) {
    if (!IsValidFileHeader(file)) { return; }
    header = *static_cast<const SoundArchiveFile::FileHeader*>(file);
}
// 0x10ed1c0 _ZN2nn3atk6detail22SoundArchiveFileReader8FinalizeEv
void SoundArchiveFileReader::Finalize() { stringBlock = nullptr; infoBlock = nullptr; }
// 0x10ed1d0 _ZN2nn3atk6detail22SoundArchiveFileReader14SetStringBlockEPKv
void SoundArchiveFileReader::SetStringBlock(const void* p) { stringBlock = &static_cast<const SoundArchiveFile::StringBlock*>(p)->body; }
// 0x10ed1e0 _ZN2nn3atk6detail22SoundArchiveFileReader12SetInfoBlockEPKv
void SoundArchiveFileReader::SetInfoBlock(const void* p) { infoBlock = &static_cast<const SoundArchiveFile::InfoBlock*>(p)->body; }
// 0x10ed1f0 _ZNK2nn3atk6detail22SoundArchiveFileReader9GetItemIdEPKc
SoundArchive::ItemId SoundArchiveFileReader::GetItemId(const char* name) const { if (stringBlock == nullptr) { return SoundArchive::InvalidId; } return stringBlock->GetItemId(1, name); }
// 0x10ed210 _ZNK2nn3atk6detail22SoundArchiveFileReader12GetItemLabelEj
const char* SoundArchiveFileReader::GetItemLabel(ItemId id) const {
    if (stringBlock == nullptr) { return nullptr; }
    const u32 string = infoBlock->GetItemStringId(id); if (string == SoundArchive::InvalidId) { return nullptr; }
    return stringBlock->GetString(string);
}
// 0x10ed260 _ZNK2nn3atk6detail22SoundArchiveFileReader13GetItemFileIdEj
SoundArchive::FileId SoundArchiveFileReader::GetItemFileId(ItemId id) const { return infoBlock->GetItemFileId(id); }
// 0x10ed270 _ZNK2nn3atk6detail22SoundArchiveFileReader21GetItemPrefetchFileIdEj
SoundArchive::FileId SoundArchiveFileReader::GetItemPrefetchFileId(ItemId id) const { return infoBlock->GetItemPrefetchFileId(id); }
// 0x10ed280 _ZNK2nn3atk6detail22SoundArchiveFileReader14GetPlayerCountEv
u32 SoundArchiveFileReader::GetPlayerCount() const { return infoBlock->GetPlayerInfoReferenceTable().count; }
// 0x10ed2a0 _ZNK2nn3atk6detail22SoundArchiveFileReader19GetWaveArchiveCountEv
u32 SoundArchiveFileReader::GetWaveArchiveCount() const { return infoBlock->GetWaveArchiveInfoReferenceTable().count; }
// 0x10ed2c0 _ZNK2nn3atk6detail22SoundArchiveFileReader12GetFileCountEv
u32 SoundArchiveFileReader::GetFileCount() const { return infoBlock->GetFileInfoReferenceTable().count; }
// 0x10ed2e0 _ZNK2nn3atk6detail22SoundArchiveFileReader13ReadSoundInfoEjPNS0_12SoundArchive9SoundInfoE
bool SoundArchiveFileReader::ReadSoundInfo(ItemId id, SoundArchive::SoundInfo* info) const {
    const SoundArchiveFile::SoundInfo* src = infoBlock->GetSoundInfo(id); if (src == nullptr) { return false; }
    info->fileId = src->fileId; info->playerId = src->playerId; info->volume = src->volume;
    info->panMode = src->GetPanMode(); info->panCurve = src->GetPanCurve(); info->singlePlayType = src->GetSinglePlayType(); info->singlePlayDuration = src->GetSinglePlayDuration();
    info->playerPriority = src->GetPlayerPriority(); info->actorPlayerId = src->GetActorPlayerId(); info->remoteFilter = src->remoteFilter;
    info->isFrontBypass = src->IsFrontBypass();
    return true;
}
// 0x10ed390 _ZNK2nn3atk6detail22SoundArchiveFileReader12ReadBankInfoEjPNS0_12SoundArchive8BankInfoE
bool SoundArchiveFileReader::ReadBankInfo(ItemId id, SoundArchive::BankInfo* info) const {
    const SoundArchiveFile::BankInfo* src = infoBlock->GetBankInfo(id); if (src == nullptr) { return false; }
    info->fileId = src->fileId; return true;
}
// 0x10ed3d0 _ZNK2nn3atk6detail22SoundArchiveFileReader14ReadPlayerInfoEjPNS0_12SoundArchive10PlayerInfoE
bool SoundArchiveFileReader::ReadPlayerInfo(ItemId id, SoundArchive::PlayerInfo* info) const {
    const SoundArchiveFile::PlayerInfo* src = infoBlock->GetPlayerInfo(id); if (src == nullptr) { return false; }
    info->playableSoundCount = src->playableSoundCount; info->playerHeapSize = src->GetPlayerHeapSize(); return true;
}
// 0x10ed410 _ZNK2nn3atk6detail22SoundArchiveFileReader18ReadSoundGroupInfoEjPNS0_12SoundArchive14SoundGroupInfoE
bool SoundArchiveFileReader::ReadSoundGroupInfo(ItemId id, SoundArchive::SoundGroupInfo* info) const {
    const SoundArchiveFile::SoundGroupInfo* src = infoBlock->GetSoundGroupInfo(id); if (src == nullptr) { return false; }
    info->startId = src->startId; info->endId = src->endId; info->fileIdTable = src->GetFileIdTable(); return true;
}
// 0x10ed460 _ZNK2nn3atk6detail22SoundArchiveFileReader13ReadGroupInfoEjPNS0_12SoundArchive9GroupInfoE
bool SoundArchiveFileReader::ReadGroupInfo(ItemId id, SoundArchive::GroupInfo* info) const {
    const SoundArchiveFile::GroupInfo* src = infoBlock->GetGroupInfo(id); if (src == nullptr) { return false; }
    info->fileId = src->fileId;
    const SoundArchiveFile::FileInfo* file = infoBlock->GetFileInfo(info->fileId); if (file == nullptr) { return false; }
    switch (file->GetFileLocationType()) {
    case SoundArchiveFile::FileLocationType_Internal: info->fileSize = file->GetInternalFileInfo()->size; return true;
    case SoundArchiveFile::FileLocationType_External: file->GetExternalFilePath(); info->fileSize = 0xffffffff; return true;
    default: return false;
    }
}
// 0x10ed4f0 _ZNK2nn3atk6detail22SoundArchiveFileReader12ReadFileInfoEjPNS0_12SoundArchive8FileInfoEi
bool SoundArchiveFileReader::ReadFileInfo(SoundArchive::FileId id, SoundArchive::FileInfo* info, int) const {
    const SoundArchiveFile::FileInfo* src = infoBlock->GetFileInfo(id); if (src == nullptr) { return false; }
    switch (src->GetFileLocationType()) {
    case SoundArchiveFile::FileLocationType_Internal: {
        const SoundArchiveFile::InternalFileInfo* file = src->GetInternalFileInfo(); info->fileSize = file->size;
        const u32 offset = file->toFile.offset; info->offsetFromFileBlockHead = offset == 0xffffffff ? 0xffffffff : offset + sizeof(SoundArchiveFile::BlockHeader); return true;
    }
    case SoundArchiveFile::FileLocationType_External: info->externalFilePath = src->GetExternalFilePath(); return true;
    default: return false;
    }
}
// 0x10ed580 _ZNK2nn3atk6detail22SoundArchiveFileReader19ReadWaveArchiveInfoEjPNS0_12SoundArchive15WaveArchiveInfoE
bool SoundArchiveFileReader::ReadWaveArchiveInfo(ItemId id, SoundArchive::WaveArchiveInfo* info) const {
    const SoundArchiveFile::WaveArchiveInfo* src = infoBlock->GetWaveArchiveInfo(id); if (src == nullptr) { return false; }
    info->fileId = src->fileId; info->waveCount = src->GetWaveCount(); info->isLoadIndividual = src->isLoadIndividual; return true;
}
// 0x10ed5d0 _ZNK2nn3atk6detail22SoundArchiveFileReader26ReadSoundArchivePlayerInfoEPNS0_12SoundArchive22SoundArchivePlayerInfoE
bool SoundArchiveFileReader::ReadSoundArchivePlayerInfo(SoundArchive::SoundArchivePlayerInfo* info) const {
    const SoundArchiveFile::SoundArchivePlayerInfo* src = infoBlock->GetSoundArchivePlayerInfo(); if (src == nullptr) { return false; }
    info->sequenceSoundCount = src->sequenceSoundCount; info->sequenceTrackCount = src->sequenceTrackCount; info->streamSoundCount = src->streamSoundCount; info->streamTrackCount = src->streamTrackCount;
    info->streamChannelCount = src->streamChannelCount; info->waveSoundCount = src->waveSoundCount; info->waveTrackCount = src->waveTrackCount;
    if (header.version >= VersionPrefetch) { info->streamBufferTimes = src->streamBufferTimes; } else { info->streamBufferTimes = 1; }
    info->isAdvancedWaveSoundEnabled = (src->options & 1) != 0; return true;
}
// 0x10ed670 _ZNK2nn3atk6detail22SoundArchiveFileReader15ReadSound3DInfoEjPNS0_12SoundArchive11Sound3DInfoE
bool SoundArchiveFileReader::ReadSound3DInfo(ItemId id, SoundArchive::Sound3DInfo* info) const {
    const SoundArchiveFile::SoundInfo* sound = infoBlock->GetSoundInfo(id); if (sound == nullptr) { return false; }
    const SoundArchiveFile::Sound3DInfo* src = sound->GetSound3DInfo(); if (src == nullptr) { return false; }
    info->flags = src->flags; info->decayRatio = src->decayRatio; info->decayCurve = src->decayCurve; info->dopplerFactor = src->dopplerFactor; return true;
}
// 0x10ed6d0 _ZNK2nn3atk6detail22SoundArchiveFileReader21ReadSequenceSoundInfoEjPNS0_12SoundArchive17SequenceSoundInfoE
bool SoundArchiveFileReader::ReadSequenceSoundInfo(ItemId id, SoundArchive::SequenceSoundInfo* info) const {
    const SoundArchiveFile::SoundInfo* sound = infoBlock->GetSoundInfo(id); if (sound == nullptr) { return false; }
    if (sound->GetSoundType() != SoundArchive::SoundType_Sequence) { return false; }
    const SoundArchiveFile::SequenceSoundInfo& src = sound->GetSequenceSoundInfo();
    info->startOffset = src.GetStartOffset(); info->allocateTrackFlags = src.allocateTrackFlags; info->channelPriority = src.GetChannelPriority(); info->isReleasePriorityFix = src.IsReleasePriorityFix();
    src.GetBankIds(info->bankIds); return true;
}
// 0x10ed760 _ZNK2nn3atk6detail22SoundArchiveFileReader19ReadStreamSoundInfoEjPNS0_12SoundArchive15StreamSoundInfoE
bool SoundArchiveFileReader::ReadStreamSoundInfo(ItemId id, SoundArchive::StreamSoundInfo* info) const {
    const SoundArchiveFile::SoundInfo* sound = infoBlock->GetSoundInfo(id); if (sound == nullptr) { return false; }
    if (sound->GetSoundType() != SoundArchive::SoundType_Stream) { return false; }
    const SoundArchiveFile::StreamSoundInfo& src = sound->GetStreamSoundInfo();
    info->allocateTrackFlags = src.allocateTrackFlags; info->allocateChannelCount = src.allocateChannelCount;
    const SoundArchiveFile::StreamSoundExtension* extension = src.GetExtension();
    if (extension != nullptr) { info->streamFileType = extension->streamFileType; info->decodeMode = extension->decodeMode; } else { info->streamFileType = 1; info->decodeMode = 0; }
    if (header.version >= VersionSendValue) {
        info->pitch = src.pitch; const SoundArchive::SendValue send = src.GetSendValue();
        info->mainSend = send.mainSend; for (int i = 0; i < 3; i++) { info->fxSend[i] = send.fxSend[i]; }
    } else { info->pitch = 1.0f; info->mainSend = 127; for (int i = 0; i < 3; i++) { info->fxSend[i] = 0; } }
    if (header.version >= VersionPrefetch) { info->prefetchFileId = src.prefetchFileId; } else { info->prefetchFileId = SoundArchive::InvalidId; }
    const SoundArchiveFile::StreamTrackInfoTable* table = src.GetTrackInfoTable(); if (table == nullptr) { return true; }
    const u32 trackCount = table->GetTrackCount();
    for (u32 i = 0; i < SoundArchive::StreamTrackCount && i < trackCount; i++) {
        const SoundArchiveFile::StreamTrackInfo* track = table->GetTrackInfo(i); SoundArchive::StreamTrackInfo& out = info->trackInfo[i];
        out.volume = track->volume; out.pan = track->pan; out.span = track->span; out.flags = track->flags;
        const u32 channelCount = static_cast<u8>(track->GetChannelTable().count); out.channelCount = static_cast<u8>(channelCount);
        if (header.version >= VersionSendValue) { const SoundArchive::SendValue send = track->GetSendValue(); out.mainSend = send.mainSend; for (int k = 0; k < 3; k++) { out.fxSend[k] = send.fxSend[k]; } }
        else { out.mainSend = 127; for (int k = 0; k < 3; k++) { out.fxSend[k] = 0; } }
        if (header.version >= VersionSendValue) { out.lpfFreq = track->lpfFreq; out.biquadType = track->biquadType; out.biquadValue = track->biquadValue; }
        else { out.lpfFreq = 64; out.biquadType = 0; out.biquadValue = 0; }
        const u32 count = channelCount < 2 ? channelCount : 2;
        for (u32 k = 0; k < count; k++) { out.globalChannelIndex[k] = track->GetChannelTable().index[k]; }
    }
    return true;
}
// 0x10eda10 _ZNK2nn3atk6detail22SoundArchiveFileReader20ReadStreamSoundInfo2EjPNS0_12SoundArchive16StreamSoundInfo2E
bool SoundArchiveFileReader::ReadStreamSoundInfo2(ItemId id, SoundArchive::StreamSoundInfo2* info) const {
    const SoundArchiveFile::SoundInfo* sound = infoBlock->GetSoundInfo(id); if (sound == nullptr) { return false; }
    if (sound->GetSoundType() != SoundArchive::SoundType_Stream) { return false; }
    const SoundArchiveFile::StreamSoundExtension* src = sound->GetStreamSoundInfo().GetExtension(); if (src == nullptr) { return false; }
    info->isLoop = src->isLoop == 1; info->loopStartFrame = src->loopStartFrame; info->loopEndFrame = src->loopEndFrame; return true;
}
// 0x10eda90 _ZNK2nn3atk6detail22SoundArchiveFileReader17ReadWaveSoundInfoEjPNS0_12SoundArchive13WaveSoundInfoE
bool SoundArchiveFileReader::ReadWaveSoundInfo(ItemId id, SoundArchive::WaveSoundInfo* info) const {
    const SoundArchiveFile::SoundInfo* sound = infoBlock->GetSoundInfo(id); if (sound == nullptr) { return false; }
    if (sound->GetSoundType() != SoundArchive::SoundType_Wave) { return false; }
    const SoundArchiveFile::WaveSoundInfo& src = sound->GetWaveSoundInfo();
    info->index = src.index; info->allocateTrackCount = src.allocateTrackCount; info->channelPriority = src.GetChannelPriority(); info->isReleasePriorityFix = src.GetIsReleasePriorityFix() != 0; return true;
}
// 0x10edb20 _ZNK2nn3atk6detail22SoundArchiveFileReader25ReadAdvancedWaveSoundInfoEjPNS0_12SoundArchive21AdvancedWaveSoundInfoE
bool SoundArchiveFileReader::ReadAdvancedWaveSoundInfo(ItemId id, SoundArchive::AdvancedWaveSoundInfo* info) const {
    const SoundArchiveFile::SoundInfo* sound = infoBlock->GetSoundInfo(id); if (sound == nullptr) { return false; }
    if (sound->GetSoundType() != SoundArchive::SoundType_Wave) { return false; }
    info->waveSoundInfoIndex = sound->GetAdvancedWaveSoundInfo().waveSoundInfoIndex; return true;
}
// 0x10edb80 _ZNK2nn3atk6detail22SoundArchiveFileReader21GetWaveArchiveIdTableEj
const FileUtil::Table<u32>* SoundArchiveFileReader::GetWaveArchiveIdTable(ItemId id) const {
    switch (GetItemType(id)) {
    case SoundArchive::ItemType_Sound:
        if (infoBlock->GetSoundInfo(id)->GetSoundType() != SoundArchive::SoundType_Wave) { return nullptr; }
        for (u32 i = 0; i < infoBlock->GetSoundGroupInfoReferenceTable().count; i++) {
            const SoundArchiveFile::SoundGroupInfo* group = infoBlock->GetSoundGroupInfo(i | SoundArchive::ItemType_SoundGroup << 24);
            if (group->startId <= id && id <= group->endId) { return group->GetWaveSoundGroupInfo()->GetWaveArchiveItemIdTable(); }
        }
        return nullptr;
    case SoundArchive::ItemType_SoundGroup: return infoBlock->GetSoundGroupInfo(id)->GetWaveSoundGroupInfo()->GetWaveArchiveItemIdTable();
    case SoundArchive::ItemType_Bank: return infoBlock->GetBankInfo(id)->GetWaveArchiveItemIdTable();
    default: return nullptr;
    }
}
// 0x10edcc0 _ZNK2nn3atk6detail22SoundArchiveFileReader12GetSoundTypeEj
SoundArchive::SoundType SoundArchiveFileReader::GetSoundType(ItemId id) const { const SoundArchiveFile::SoundInfo* info = infoBlock->GetSoundInfo(id); if (info == nullptr) { return SoundArchive::SoundType_Invalid; } return info->GetSoundType(); }
// 0x10edcf0 _ZNK2nn3atk6detail22SoundArchiveFileReader17GetSoundUserParamEj
u32 SoundArchiveFileReader::GetSoundUserParam(ItemId id) const { const SoundArchiveFile::SoundInfo* info = infoBlock->GetSoundInfo(id); if (info == nullptr) { return 0; } return info->GetUserParam(); }
// 0x10edd20 _ZNK2nn3atk6detail22SoundArchiveFileReader18ReadSoundUserParamEPjji
bool SoundArchiveFileReader::ReadSoundUserParam(u32* value, ItemId id, int index) const { const SoundArchiveFile::SoundInfo* info = infoBlock->GetSoundInfo(id); if (info == nullptr) { return false; } return info->ReadUserParam(value, index); }
} } }
