// nn::atk::detail::StreamSoundFileLoader: reads the head of a stream file and the places to jump to. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundFile.h"
extern "C" void* memcpy(void*, const void*, size_t);
namespace nn { namespace atk { namespace detail {
namespace { struct SeekInfo { u16 yn1, yn2; }; enum { HeaderAlignment = 64, HeaderSize = 0x60, SeekInfoMax = 16 }; inline u8* AlignUp(u8* p, size_t alignment) { return reinterpret_cast<u8*>((reinterpret_cast<uintptr_t>(p) + alignment - 1) & ~(alignment - 1)); } }
// 0x10fc8d0 _ZN2nn3atk6detail21StreamSoundFileLoader14LoadFileHeaderEPNS1_21StreamSoundFileReaderEPvm
bool StreamSoundFileLoader::LoadFileHeader(StreamSoundFileReader* reader, void* buffer, size_t size) {
    stream->Seek(0, fnd::Stream::SeekOrigin_Begin);
    u8 headerArea[HeaderSize + HeaderAlignment - 1]; u8* headerBuffer = AlignUp(headerArea, HeaderAlignment);
    if (stream->Read(headerBuffer, HeaderSize, nullptr) != HeaderSize) { return false; }
    if (!StreamSoundFileReader::IsValidFileHeader(headerBuffer)) { return false; }
    const StreamSoundFile::FileHeader& header = *reinterpret_cast<const StreamSoundFile::FileHeader*>(headerBuffer);
    const u32 infoEnd = header.GetInfoBlockOffset() + header.GetInfoBlockSize(); if (infoEnd > size) { return false; }
    stream->Seek(0, fnd::Stream::SeekOrigin_Begin);
    if (stream->Read(buffer, infoEnd, nullptr) != static_cast<s32>(infoEnd)) { return false; }
    reader->Initialize(buffer); seekBlockOffset = reader->IsAvailable() ? reader->GetSeekBlockOffset() : 0; regionDataOffset = reader->IsAvailable() ? reader->GetRegionDataOffset() : 0;
    regionInfoBytes = reader->infoBlockBody->GetStreamSoundInfo()->regionInfoBytes; return true;
}
// 0x10fca70 _ZN2nn3atk6detail21StreamSoundFileLoader17ReadSeekBlockDataEPtS3_ii
bool StreamSoundFileLoader::ReadSeekBlockData(u16* yn1, u16* yn2, int blockIndex, int channelCount) {
    const size_t loadSize = channelCount * sizeof(SeekInfo); const s64 offset = seekBlockOffset + sizeof(StreamSoundFile::BlockHeader) + static_cast<s64>(blockIndex) * loadSize;
    stream->Seek(offset, fnd::Stream::SeekOrigin_Begin);
    if (loadSize > sizeof(SeekInfo) * SeekInfoMax) { return false; }
    u8 area[0xc0 + HeaderAlignment - 1]; u8* seekBuffer = AlignUp(area, HeaderAlignment);
    if (stream->Read(seekBuffer, loadSize, nullptr) != loadSize) { return false; }
    const u16* info = reinterpret_cast<const u16*>(seekBuffer); for (int i = 0; i < channelCount; i++) { yn1[i] = info[i * 2]; yn2[i] = info[i * 2 + 1]; }
    return true;
}
// 0x10fcbc0 _ZNK2nn3atk6detail21StreamSoundFileLoader14ReadRegionInfoEPNS1_15StreamSoundFile10RegionInfoEj
bool StreamSoundFileLoader::ReadRegionInfo(StreamSoundFile::RegionInfo* info, u32 index) const {
    if (regionDataOffset == 0 || regionInfoBytes == 0) { return false; }
    stream->Seek(regionDataOffset + static_cast<s64>(regionInfoBytes) * index, fnd::Stream::SeekOrigin_Begin);
    u8 area[sizeof(StreamSoundFile::RegionInfo) + HeaderAlignment - 1]; u8* buffer = AlignUp(area, HeaderAlignment);
    if (stream->Read(buffer, sizeof(StreamSoundFile::RegionInfo), nullptr) != sizeof(StreamSoundFile::RegionInfo)) { return false; }
    memcpy(info, buffer, sizeof(StreamSoundFile::RegionInfo)); return true;
}
} } }
