// nn::atk::detail::WaveFile: the file "FWAV" with one wave. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundPlayer.h"
namespace nn { namespace atk { namespace detail {
// 0x10f09b0 _ZNK2nn3atk6detail8WaveFile10FileHeader12GetInfoBlockEv
const WaveFile::InfoBlock* WaveFile::FileHeader::GetInfoBlock() const { for (int i = 0; i < dataBlocks; ++i) { if (block[i].typeId == 0x7000) { if (block[i].offset == 0) { return nullptr; } return static_cast<const InfoBlock*>(AddOffset(this, block[i].offset)); } } return nullptr; }
// 0x10f0a00 _ZNK2nn3atk6detail8WaveFile10FileHeader12GetDataBlockEv
const WaveFile::DataBlock* WaveFile::FileHeader::GetDataBlock() const { for (int i = 0; i < dataBlocks; ++i) { if (block[i].typeId == 0x7001) { if (block[i].offset == 0) { return nullptr; } return static_cast<const DataBlock*>(AddOffset(this, block[i].offset)); } } return nullptr; }
// 0x10f0a60 _ZNK2nn3atk6detail8WaveFile13InfoBlockBody14GetChannelInfoEj
const WaveFile::ChannelInfo& WaveFile::InfoBlockBody::GetChannelInfo(u32 index) const { return *static_cast<const ChannelInfo*>(channelInfoTable.GetReferedItem(index)); }
// 0x10f0a90 _ZNK2nn3atk6detail8WaveFile11ChannelInfo17GetSamplesAddressEPKv
const void* WaveFile::ChannelInfo::GetSamplesAddress(const void* data) const { return AddOffset(data, toSamples.offset); }
// 0x10f0aa0 _ZNK2nn3atk6detail8WaveFile11ChannelInfo12GetAdpcmInfoEv
const WaveFile::AdpcmInfo& WaveFile::ChannelInfo::GetAdpcmInfo() const { return *static_cast<const AdpcmInfo*>(AddOffset(this, toAdpcmInfo.offset)); }
} } }
