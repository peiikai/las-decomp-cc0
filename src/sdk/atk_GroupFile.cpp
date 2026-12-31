// nn::atk::detail::GroupFile: several files of a sound archive in one. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_GroupFile.h"
namespace nn { namespace atk { namespace detail {
// 0x10eb550 _ZNK2nn3atk6detail9GroupFile10FileHeader12GetInfoBlockEv
const GroupFile::InfoBlock* GroupFile::FileHeader::GetInfoBlock() const { return static_cast<const InfoBlock*>(GetBlock(0x7800)); }
// 0x10eb5b0 _ZNK2nn3atk6detail9GroupFile10FileHeader12GetFileBlockEv
const GroupFile::FileBlock* GroupFile::FileHeader::GetFileBlock() const { return static_cast<const FileBlock*>(GetBlock(0x7801)); }
// 0x10eb610 _ZNK2nn3atk6detail9GroupFile10FileHeader14GetInfoExBlockEv
const GroupFile::InfoExBlock* GroupFile::FileHeader::GetInfoExBlock() const { return static_cast<const InfoExBlock*>(GetBlock(0x7802)); }
} } }
