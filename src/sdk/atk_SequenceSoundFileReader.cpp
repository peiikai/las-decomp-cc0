// nn::atk::detail::SequenceSoundFileReader. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundFile.h"
namespace nn { namespace atk { namespace detail {
namespace {
inline bool IsValidFileHeader(const void* file) {
    const FileUtil::BinaryFileHeader& header = *static_cast<const FileUtil::BinaryFileHeader*>(file);
    if (header.signature != 0x51455346) { return false; }
    if (static_cast<s16>(header.byteOrder) != static_cast<s16>(0xfeff)) { return false; }
    return header.version >= 0x10000 && header.version <= 0x20000;
}
}
// 0x10f6e40 _ZN2nn3atk6detail23SequenceSoundFileReaderC2EPKv
SequenceSoundFileReader::SequenceSoundFileReader(const void* file) : header(nullptr), sequenceData(nullptr), labelBlockBody(nullptr) {
    if (!IsValidFileHeader(file)) { return; }
    header = static_cast<const SequenceSoundFile::FileHeader*>(file);
    const SequenceSoundFile::DataBlock* dataBlock = header->GetDataBlock(); if (dataBlock->header.signature != 0x41544144) { return; }
    const SequenceSoundFile::LabelBlock* labelBlock = header->GetLabelBlock(); if (labelBlock->header.signature != 0x4c42414c) { return; }
    sequenceData = dataBlock->sequenceData; labelBlockBody = &labelBlock->body;
}
// 0x10f6ee0 _ZNK2nn3atk6detail23SequenceSoundFileReader15GetSequenceDataEv
const void* SequenceSoundFileReader::GetSequenceData() const { return sequenceData; }
// 0x10f6ef0 _ZNK2nn3atk6detail23SequenceSoundFileReader16GetOffsetByLabelEPKcPj
bool SequenceSoundFileReader::GetOffsetByLabel(const char* label, u32* offset) const { return labelBlockBody->GetOffsetByLabel(label, offset); }
} } }
