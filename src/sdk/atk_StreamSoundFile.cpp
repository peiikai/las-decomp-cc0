// nn::atk::detail::StreamSoundFile. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundFile.h"
namespace nn { namespace atk { namespace detail {
// 0x10fc660 _ZNK2nn3atk6detail15StreamSoundFile10FileHeader12HasSeekBlockEv
bool StreamSoundFile::FileHeader::HasSeekBlock() const { return GetReferenceBy(TypeId_SeekBlock) != nullptr; }
// 0x10fc6b0 _ZNK2nn3atk6detail15StreamSoundFile10FileHeader14HasRegionBlockEv
bool StreamSoundFile::FileHeader::HasRegionBlock() const { return GetReferenceBy(TypeId_RegionBlock) != nullptr; }
// 0x10fc700 _ZNK2nn3atk6detail15StreamSoundFile10FileHeader16GetInfoBlockSizeEv
u32 StreamSoundFile::FileHeader::GetInfoBlockSize() const { return GetReferenceBy(TypeId_InfoBlock)->size; }
// 0x10fc720 _ZNK2nn3atk6detail15StreamSoundFile10FileHeader18GetInfoBlockOffsetEv
u32 StreamSoundFile::FileHeader::GetInfoBlockOffset() const { return GetReferenceBy(TypeId_InfoBlock)->offset; }
// 0x10fc740 _ZNK2nn3atk6detail15StreamSoundFile10FileHeader18GetSeekBlockOffsetEv
u32 StreamSoundFile::FileHeader::GetSeekBlockOffset() const { return GetReferenceBy(TypeId_SeekBlock)->offset; }
// 0x10fc760 _ZNK2nn3atk6detail15StreamSoundFile10FileHeader18GetDataBlockOffsetEv
u32 StreamSoundFile::FileHeader::GetDataBlockOffset() const { return GetReferenceBy(TypeId_DataBlock)->offset; }
// 0x10fc780 _ZNK2nn3atk6detail15StreamSoundFile10FileHeader20GetRegionBlockOffsetEv
u32 StreamSoundFile::FileHeader::GetRegionBlockOffset() const { return GetReferenceBy(TypeId_RegionBlock)->offset; }
// 0x10fc7a0 _ZNK2nn3atk6detail15StreamSoundFile13InfoBlockBody18GetStreamSoundInfoEv
const StreamSoundFile::StreamSoundInfo* StreamSoundFile::InfoBlockBody::GetStreamSoundInfo() const { if (toStreamSoundInfo.typeId != TypeId_StreamSoundInfo) { return nullptr; } return static_cast<const StreamSoundInfo*>(AddOffset(this, toStreamSoundInfo.offset)); }
// 0x10fc7d0 _ZNK2nn3atk6detail15StreamSoundFile13InfoBlockBody17GetTrackInfoTableEv
const StreamSoundFile::TrackInfoTable* StreamSoundFile::InfoBlockBody::GetTrackInfoTable() const { if (toTrackInfoTable.typeId != 0x101) { return nullptr; } return static_cast<const TrackInfoTable*>(AddOffset(this, toTrackInfoTable.offset)); }
// 0x10fc7f0 _ZNK2nn3atk6detail15StreamSoundFile13InfoBlockBody19GetChannelInfoTableEv
const StreamSoundFile::ChannelInfoTable* StreamSoundFile::InfoBlockBody::GetChannelInfoTable() const { if (toChannelInfoTable.typeId != 0x101) { return nullptr; } return static_cast<const ChannelInfoTable*>(AddOffset(this, toChannelInfoTable.offset)); }
// 0x10fc810 _ZNK2nn3atk6detail15StreamSoundFile14TrackInfoTable12GetTrackInfoEj
const StreamSoundFile::TrackInfo* StreamSoundFile::TrackInfoTable::GetTrackInfo(u32 index) const { if (index >= table.count) { return nullptr; } if (table.item[index].typeId != TypeId_TrackInfo) { return nullptr; } return static_cast<const TrackInfo*>(table.GetReferedItem(index)); }
// 0x10fc860 _ZNK2nn3atk6detail15StreamSoundFile16ChannelInfoTable14GetChannelInfoEj
const StreamSoundFile::ChannelInfo* StreamSoundFile::ChannelInfoTable::GetChannelInfo(u32 index) const { if (index >= table.count) { return nullptr; } if (table.item[index].typeId != TypeId_ChannelInfo) { return nullptr; } return static_cast<const ChannelInfo*>(table.GetReferedItem(index)); }
// 0x10fc8b0 _ZNK2nn3atk6detail15StreamSoundFile11ChannelInfo22GetDspAdpcmChannelInfoEv
const StreamSoundFile::DspAdpcmChannelInfo* StreamSoundFile::ChannelInfo::GetDspAdpcmChannelInfo() const { if (toDetailChannelInfo.typeId != 0x300) { return nullptr; } return static_cast<const DspAdpcmChannelInfo*>(AddOffset(this, toDetailChannelInfo.offset)); }
} } }
