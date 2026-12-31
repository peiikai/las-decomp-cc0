// nn::atk::detail::StreamSoundPrefetchFile: the parts of the file "FSTP". The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundPrefetchFile.h"
namespace nn { namespace atk { namespace detail {
namespace driver {
// 0x1105060 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileHeader12GetInfoBlockEv
const StreamSoundFile::InfoBlock* StreamSoundPrefetchFileHeader::GetInfoBlock() const { return static_cast<const StreamSoundFile::InfoBlock*>(GetBlock(StreamSoundFile::TypeId_InfoBlock)); }
// 0x11050b0 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileHeader20GetPrefetchDataBlockEv
const StreamSoundPrefetchFile::PrefetchDataBlock* StreamSoundPrefetchFileHeader::GetPrefetchDataBlock() const { return static_cast<const StreamSoundPrefetchFile::PrefetchDataBlock*>(GetBlock(StreamSoundPrefetchFile::TypeId_PrefetchDataBlock)); }
// 0x1105110 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileHeader14HasRegionBlockEv
bool StreamSoundPrefetchFileHeader::HasRegionBlock() const { return GetBlock(StreamSoundFile::TypeId_RegionBlock) != nullptr; }
// 0x1105170 _ZNK2nn3atk6detail6driver29StreamSoundPrefetchFileHeader20GetRegionBlockOffsetEv
u32 StreamSoundPrefetchFileHeader::GetRegionBlockOffset() const { const FileUtil::ReferenceWithSize* reference = GetReferenceBy(StreamSoundFile::TypeId_RegionBlock); if (reference == nullptr) { return 0; } return reference->offset; }
}
// 0x11051c0 _ZNK2nn3atk6detail23StreamSoundPrefetchFile12PrefetchData17GetPrefetchSampleEv
const StreamSoundPrefetchFile::PrefetchSample* StreamSoundPrefetchFile::PrefetchData::GetPrefetchSample() const { return static_cast<const PrefetchSample*>(AddOffset(this, toPrefetchSample.offset)); }
// 0x11051d0 _ZNK2nn3atk6detail23StreamSoundPrefetchFile14PrefetchSample16GetSampleAddressEv
const void* StreamSoundPrefetchFile::PrefetchSample::GetSampleAddress() const { return data; }
} } }
