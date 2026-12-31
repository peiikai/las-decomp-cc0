// nn::atk::detail::WaveFileReader: what the player must know of a wave. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundPlayer.h"
namespace nn { namespace atk { namespace detail {
namespace {
inline bool IsValidFileHeader(const void* file) {
    const FileUtil::BinaryFileHeader& header = *static_cast<const FileUtil::BinaryFileHeader*>(file);
    if (header.signature != 0x56415746) { return false; }
    if (static_cast<s16>(header.byteOrder) != static_cast<s16>(0xfeff)) { return false; }
    return header.version >= 0x10000 && header.version <= 0x10200;
}
inline SampleFormat GetSampleFormat(u8 encoding) { return static_cast<SampleFormat>(encoding < 2 ? encoding : 2); }
}
// 0x10f0670 _ZN2nn3atk6detail17ConvertWaveFormatEh
SampleFormat ConvertWaveFormat(u8 value) { switch (value) { case 0: return SampleFormat_PcmS8; case 1: return SampleFormat_PcmS16; case 2: return SampleFormat_DspAdpcm; default: return SampleFormat_DspAdpcm; } }
// 0x10f0690 _ZN2nn3atk6detail14WaveFileReaderC2EPKvh
WaveFileReader::WaveFileReader(const void* file, u8 waveType) : header(nullptr), infoBlockBody(nullptr), dataBlockBody(nullptr), type(waveType) {
    switch (type) {
    case 0: {
        if (!IsValidFileHeader(file)) { return; }
        header = static_cast<const WaveFile::FileHeader*>(file); const WaveFile::InfoBlock* infoBlock = header->GetInfoBlock(); const WaveFile::DataBlock* dataBlock = header->GetDataBlock();
        if (infoBlock == nullptr) { return; } if (dataBlock == nullptr) { return; }
        if (infoBlock->header.signature != 0x4f464e49) { return; } if (dataBlock->header.signature != 0x41544144) { return; }
        infoBlockBody = &infoBlock->body; dataBlockBody = dataBlock->body; break;
    }
    case 1: dspAdpcmReader.header = static_cast<const DspAdpcmFile*>(file); break;
    }
}
// 0x10f0780 _ZNK2nn3atk6detail14WaveFileReader12ReadWaveInfoEPNS1_8WaveInfoEPKv
bool WaveFileReader::ReadWaveInfo(WaveInfo* info, const void* data) const {
    switch (type) {
    case 0: {
        const SampleFormat format = GetSampleFormat(infoBlockBody->encoding); const int channelCount = infoBlockBody->channelInfoTable.count;
        info->format = format; info->channelCount = channelCount; info->sampleRate = infoBlockBody->sampleRate; info->isLoop = infoBlockBody->isLoop == 1; info->loopStart = infoBlockBody->loopStart; info->loopEnd = infoBlockBody->frameCount; info->dataSize = static_cast<size_t>(header->fileSize) - 0x20;
        info->originalLoopStart = header->version >= 0x10200 ? infoBlockBody->originalLoopStart : infoBlockBody->loopStart;
        for (int i = 0; i < channelCount; i++) {
            if (i >= 2) { continue; }
            const WaveFile::ChannelInfo& channelInfo = infoBlockBody->GetChannelInfo(i);
            if (channelInfo.toAdpcmInfo.offset != 0) { const WaveFile::AdpcmInfo& adpcmInfo = channelInfo.GetAdpcmInfo(); reinterpret_cast<WaveFile::AdpcmStart&>(info->channel[i].parameter) = reinterpret_cast<const WaveFile::AdpcmStart&>(adpcmInfo); info->channel[i].loopContext = adpcmInfo.loopContext; }
            info->channel[i].address = channelInfo.GetSamplesAddress(dataBlockBody);
            const WaveFile::ChannelInfo& last = infoBlockBody->GetChannelInfo(channelCount - 1); info->channel[i].size = header->GetDataBlock()->header.size - sizeof(WaveFile::BlockHeader) - last.toSamples.offset;
        }
        break;
    }
    case 1: dspAdpcmReader.ReadWaveInfo(info); break;
    }
    return true;
}
} } }
