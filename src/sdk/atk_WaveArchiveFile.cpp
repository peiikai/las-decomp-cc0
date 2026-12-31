// nn::atk::detail::WaveArchiveFile: the file "FWAR" with many waves. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveArchiveFile.h"
namespace nn { namespace atk { namespace detail {
// 0x10f0220 _ZNK2nn3atk6detail15WaveArchiveFile10FileHeader12GetInfoBlockEv
const WaveArchiveFile::InfoBlock* WaveArchiveFile::FileHeader::GetInfoBlock() const { return static_cast<const InfoBlock*>(AddOffset(this, static_cast<u32>(GetReferenceBy(0x6800)->offset))); }
// 0x10f0250 _ZNK2nn3atk6detail15WaveArchiveFile10FileHeader18GetInfoBlockOffsetEv
u32 WaveArchiveFile::FileHeader::GetInfoBlockOffset() const { return GetReferenceBy(0x6800)->offset; }
// 0x10f0280 _ZNK2nn3atk6detail15WaveArchiveFile10FileHeader12GetFileBlockEv
const WaveArchiveFile::FileBlock* WaveArchiveFile::FileHeader::GetFileBlock() const { return static_cast<const FileBlock*>(AddOffset(this, static_cast<u32>(GetReferenceBy(0x6801)->offset))); }
// 0x10f02b0 _ZNK2nn3atk6detail15WaveArchiveFile10FileHeader18GetFileBlockOffsetEv
u32 WaveArchiveFile::FileHeader::GetFileBlockOffset() const { return GetReferenceBy(0x6801)->offset; }
} } }
