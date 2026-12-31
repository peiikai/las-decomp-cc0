// nn::atk::detail::StreamSoundFileReader. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundFile.h"
namespace nn { namespace atk { namespace detail {
namespace {
inline bool IsValid(const void* file) {
    const FileUtil::BinaryFileHeader& header = *static_cast<const FileUtil::BinaryFileHeader*>(file);
    if (header.signature != 0x4d545346) { return false; }
    if (static_cast<s16>(header.byteOrder) != static_cast<s16>(0xfeff)) { return false; }
    return header.version >= 0x10000 && header.version <= 0x60300;
}
}
// 0x10fcc90 _ZN2nn3atk6detail21StreamSoundFileReaderC2Ev
StreamSoundFileReader::StreamSoundFileReader() : header(nullptr), infoBlockBody(nullptr) {}
// 0x10fcca0 _ZN2nn3atk6detail21StreamSoundFileReader10InitializeEPKv
void StreamSoundFileReader::Initialize(const void* file) {
    if (!IsValid(file)) { return; }
    header = static_cast<const StreamSoundFile::FileHeader*>(file); const StreamSoundFile::InfoBlock* infoBlock = header->GetInfoBlock(); if (infoBlock->header.signature != 0x4f464e49) { return; }
    infoBlockBody = &infoBlock->body;
}
// 0x10fcd30 _ZN2nn3atk6detail21StreamSoundFileReader17IsValidFileHeaderEPKv
bool StreamSoundFileReader::IsValidFileHeader(const void* file) { const FileUtil::BinaryFileHeader& header = *static_cast<const FileUtil::BinaryFileHeader*>(file); if (header.signature != 0x4d545346) { return false; } if (static_cast<s16>(header.byteOrder) != static_cast<s16>(0xfeff)) { return false; } bool isValid = false; if (header.version >= 0x10000 && header.version <= 0x60300) { isValid = true; } return isValid; }
// 0x10fcd80 _ZNK2nn3atk6detail21StreamSoundFileReader20IsTrackInfoAvailableEv
bool StreamSoundFileReader::IsTrackInfoAvailable() const { return header->version <= 0x20000; }
// 0x10fcda0 _ZNK2nn3atk6detail21StreamSoundFileReader23IsOriginalLoopAvailableEv
bool StreamSoundFileReader::IsOriginalLoopAvailable() const { return header->version >= 0x50000; }
// 0x10fcdc0 _ZNK2nn3atk6detail21StreamSoundFileReader27IsRegionIndexCheckAvailableEv
bool StreamSoundFileReader::IsRegionIndexCheckAvailable() const { return header->version >= 0x60100; }
// 0x10fcde0 _ZNK2nn3atk6detail21StreamSoundFileReader19ReadStreamSoundInfoEPNS1_15StreamSoundFile15StreamSoundInfoE
bool StreamSoundFileReader::ReadStreamSoundInfo(StreamSoundFile::StreamSoundInfo* p) const {
    const StreamSoundFile::StreamSoundInfo* info = infoBlockBody->GetStreamSoundInfo();
    p->encodeMethod = info->encodeMethod; p->isLoop = info->isLoop; p->channelCount = info->channelCount; p->regionCount = info->regionCount; p->sampleRate = info->sampleRate; p->loopStart = info->loopStart; p->frameCount = info->frameCount;
    p->blockCount = info->blockCount; p->oneBlockBytes = info->oneBlockBytes; p->oneBlockSamples = info->oneBlockSamples; p->lastBlockBytes = info->lastBlockBytes; p->lastBlockSamples = info->lastBlockSamples; p->lastBlockPaddedBytes = info->lastBlockPaddedBytes;
    p->sizeofSeekInfoAtom = info->sizeofSeekInfoAtom; p->seekInfoIntervalSamples = info->seekInfoIntervalSamples; p->sampleDataOffset = info->sampleDataOffset; p->regionInfoBytes = info->regionInfoBytes; p->regionDataOffset = info->regionDataOffset;
    if (header->version >= 0x40000) { p->originalLoopStart = info->originalLoopStart; p->originalLoopEnd = info->originalLoopEnd; } else { p->originalLoopStart = info->loopStart; p->originalLoopEnd = info->frameCount; }
    if (header->version >= 0x50000) { p->secretParameter = info->secretParameter; } else { p->secretParameter = 0; }
    return true;
}
// 0x10fcef0 _ZNK2nn3atk6detail21StreamSoundFileReader19ReadStreamTrackInfoEPNS2_9TrackInfoEi
bool StreamSoundFileReader::ReadStreamTrackInfo(TrackInfo* p, int index) const {
    const StreamSoundFile::TrackInfoTable* table = infoBlockBody->GetTrackInfoTable(); if (table == nullptr) { return false; }
    if (index >= static_cast<int>(table->table.count)) { return false; }
    const StreamSoundFile::TrackInfo* info = table->GetTrackInfo(index); p->volume = info->volume; p->pan = info->pan; p->surroundPan = info->surroundPan; p->flags = info->flags;
    p->channelCount = static_cast<u8>(info->GetGlobalChannelIndexTable().GetCount()); const int count = p->channelCount < 2 ? p->channelCount : 2;
    for (int i = 0; i < count; i++) { p->globalChannelIndex[i] = info->GetGlobalChannelIndexTable().GetGlobalIndex(i); }
    return true;
}
// 0x10fcfb0 _ZNK2nn3atk6detail21StreamSoundFileReader23ReadDspAdpcmChannelInfoEPNS1_8WaveFile10AdpcmStartEPNS1_12AdpcmContextEi
bool StreamSoundFileReader::ReadDspAdpcmChannelInfo(WaveFile::AdpcmStart* param, AdpcmContext* loopParam, int index) const {
    const StreamSoundFile::DspAdpcmChannelInfo* info = infoBlockBody->GetChannelInfoTable()->GetChannelInfo(index)->GetDspAdpcmChannelInfo(); if (info == nullptr) { return false; }
    *param = info->param; *loopParam = info->loopParam; return true;
}
} } }
