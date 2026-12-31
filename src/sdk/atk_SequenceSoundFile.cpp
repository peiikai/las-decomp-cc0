// nn::atk::detail::SequenceSoundFile. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundFile.h"
namespace nn { namespace atk { namespace detail {
// 0x10f6f00 _ZNK2nn3atk6detail17SequenceSoundFile10FileHeader12GetDataBlockEv
const SequenceSoundFile::DataBlock* SequenceSoundFile::FileHeader::GetDataBlock() const { for (int i = 0; i < dataBlocks; ++i) { if (block[i].typeId == 0x5000) { if (block[i].offset == 0) { return nullptr; } return static_cast<const DataBlock*>(AddOffset(this, block[i].offset)); } } return nullptr; }
// 0x10f6f50 _ZNK2nn3atk6detail17SequenceSoundFile10FileHeader13GetLabelBlockEv
const SequenceSoundFile::LabelBlock* SequenceSoundFile::FileHeader::GetLabelBlock() const { for (int i = 0; i < dataBlocks; ++i) { if (block[i].typeId == 0x5001) { if (block[i].offset == 0) { return nullptr; } return static_cast<const LabelBlock*>(AddOffset(this, block[i].offset)); } } return nullptr; }
// 0x10f6fb0 _ZNK2nn3atk6detail17SequenceSoundFile14LabelBlockBody16GetOffsetByLabelEPKcPj
bool SequenceSoundFile::LabelBlockBody::GetOffsetByLabel(const char* label, u32* offset) const {
    const size_t length = strlen(label); const int count = table.count;
    for (int i = 0; i < count; i++) { const LabelInfo* info = GetLabelInfo(i); if (strncmp(label, info->text, length) == 0) { *offset = info->toSequenceData.offset; return true; } }
    return false;
}
} } }
