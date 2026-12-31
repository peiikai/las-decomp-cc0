// nn::atk::detail::driver::StreamSoundPrefetchFileReader. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundPrefetchFile.h"
namespace nn { namespace atk { namespace detail { namespace driver {
namespace {
inline bool IsValid(const void* file) {
    const FileUtil::BinaryFileHeader& header = *static_cast<const FileUtil::BinaryFileHeader*>(file); if (header.signature != 0x50545346) { return false; } if (static_cast<s16>(header.byteOrder) != static_cast<s16>(0xfeff)) { return false; } return header.version >= 0x10000 && header.version <= 0x50200;
}
}
// 0x1104d40 _ZN2nn3atk6detail6driver29StreamSoundPrefetchFileReaderC2Ev
StreamSoundPrefetchFileReader::StreamSoundPrefetchFileReader() { Finalize(); }
// 0x1104d60 _ZN2nn3atk6detail6driver29StreamSoundPrefetchFileReaderD2Ev
StreamSoundPrefetchFileReader::~StreamSoundPrefetchFileReader() { Finalize(); }
// 0x1104d90 _ZN2nn3atk6detail6driver29StreamSoundPrefetchFileReader10InitializeEPKv
void StreamSoundPrefetchFileReader::Initialize(const void* file) {
    if (!IsValid(file)) { return; } header = static_cast<const StreamSoundPrefetchFileHeader*>(file);
    const StreamSoundFile::InfoBlock* infoBlock = header->GetInfoBlock(); if (infoBlock->header.signature != 0x4f464e49) { return; } const StreamSoundPrefetchFile::PrefetchDataBlock* dataBlock = header->GetPrefetchDataBlock(); if (dataBlock->header.signature != 0x54414450) { return; }
    infoBlockBody = &infoBlock->body; dataBlockBody = &dataBlock->body; regionDataOffset = header != nullptr && header->HasRegionBlock() ? header->GetRegionBlockOffset() + infoBlockBody->GetStreamSoundInfo()->regionDataOffset.offset + sizeof(StreamSoundFile::BlockHeader) : 0; regionInfoBytes = infoBlockBody->GetStreamSoundInfo()->regionInfoBytes;
}
// 0x1104e80 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileReader21IsRegionInfoAvailableEv
bool StreamSoundPrefetchFileReader::IsRegionInfoAvailable() const { return header->version >= 0x30000; }
// 0x1104ea0 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileReader24IsRevisionCheckAvailableEv
bool StreamSoundPrefetchFileReader::IsRevisionCheckAvailable() const { return header->version >= 0x40000; }
// 0x1104ec0 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileReader27IsRegionIndexCheckAvailableEv
bool StreamSoundPrefetchFileReader::IsRegionIndexCheckAvailable() const { return header->version >= 0x50100; }
// 0x1104ee0 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileReader19ReadStreamSoundInfoEPNS1_15StreamSoundFile15StreamSoundInfoE
bool StreamSoundPrefetchFileReader::ReadStreamSoundInfo(StreamSoundFile::StreamSoundInfo* info) const { *info = *infoBlockBody->GetStreamSoundInfo(); return true; }
// 0x1104f30 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileReader23ReadDspAdpcmChannelInfoEPNS1_8WaveFile10AdpcmStartEPNS1_12AdpcmContextEi
bool StreamSoundPrefetchFileReader::ReadDspAdpcmChannelInfo(WaveFile::AdpcmStart* param, AdpcmContext* loopParam, int index) const {
    const StreamSoundFile::DspAdpcmChannelInfo* info = infoBlockBody->GetChannelInfoTable()->GetChannelInfo(index)->GetDspAdpcmChannelInfo(); if (info == nullptr) { return false; } *param = info->param; *loopParam = info->loopParam; return true;
}
// 0x1104fb0 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileReader16ReadPrefetchDataEPNS3_12PrefetchDataEj
bool StreamSoundPrefetchFileReader::ReadPrefetchData(PrefetchData* data, u32 index) const { const StreamSoundPrefetchFile::PrefetchData* p = static_cast<const StreamSoundPrefetchFile::PrefetchDataBlockBody*>(dataBlockBody)->GetPrefetchData(index); data->startFrame = p->startFrame; data->size = p->size; data->address = p->GetPrefetchSample()->GetSampleAddress(); return true; }
// 0x1105000 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileReader14ReadRegionInfoEPNS1_15StreamSoundFile10RegionInfoEj
bool StreamSoundPrefetchFileReader::ReadRegionInfo(StreamSoundFile::RegionInfo* info, u32 index) const { if (regionDataOffset == 0 || regionInfoBytes == 0) { return false; } const size_t offset = regionDataOffset + static_cast<size_t>(regionInfoBytes) * index; memcpy(info, AddOffset(header, offset), sizeof(StreamSoundFile::RegionInfo)); return true; }
} } } }
