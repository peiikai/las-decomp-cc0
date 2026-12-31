// nn::atk::detail::SequenceSoundFile: the file "FSEQ" with a compiled sequence and its labels. The names are guesses, after older sound libraries.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk { namespace detail {
struct SequenceSoundFile {
    struct BlockHeader { u32 signature, size; }; struct DataBlock { BlockHeader header; u8 sequenceData[1]; };
    struct LabelInfo { FileUtil::Reference toSequenceData; u32 textLength; char text[1]; };
    struct LabelBlockBody { const LabelInfo* GetLabelInfo(int index) const { return static_cast<const LabelInfo*>(table.GetReferedItem(index)); } bool GetOffsetByLabel(const char* label, u32* offset) const; FileUtil::ReferenceTable table; };   // 0x10f6fb0
    struct LabelBlock { BlockHeader header; LabelBlockBody body; };
    struct FileHeader : FileUtil::BinaryFileHeader { const DataBlock* GetDataBlock() const; const LabelBlock* GetLabelBlock() const; FileUtil::ReferenceWithSize block[2]; };   // 0x10f6f00, 0x10f6f50
};
class SequenceSoundFileReader {                                            // 0x18 bytes
public:
    explicit SequenceSoundFileReader(const void* file); const void* GetSequenceData() const; bool GetOffsetByLabel(const char* label, u32* offset) const;   // 0x10f6e40, 0x10f6ee0, 0x10f6ef0
    const SequenceSoundFile::FileHeader* header; const u8* sequenceData; const SequenceSoundFile::LabelBlockBody* labelBlockBody;
};
} } }
