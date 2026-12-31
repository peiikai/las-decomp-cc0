// nn::atk::detail::WaveArchiveFileReader. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveArchiveFile.h"
namespace nn { namespace atk { namespace detail {
namespace {
inline bool IsValidFileHeader(const void* file) {
    const FileUtil::BinaryFileHeader& header = *static_cast<const FileUtil::BinaryFileHeader*>(file);
    if (header.signature != 0x52415746) { return false; }
    if (static_cast<s16>(header.byteOrder) != static_cast<s16>(0xfeff)) { return false; }
    return header.version == 0x10000;
}
}
// 0x10f02e0 _ZN2nn3atk6detail21WaveArchiveFileReaderC2Ev
WaveArchiveFileReader::WaveArchiveFileReader() : header(nullptr), infoBlockBody(nullptr), loadTable(nullptr), isInitialized(false) {}
// 0x10f02f0 _ZN2nn3atk6detail21WaveArchiveFileReaderC2EPKvb
WaveArchiveFileReader::WaveArchiveFileReader(const void* file, bool isIndividual) : header(nullptr), infoBlockBody(nullptr), loadTable(nullptr), isInitialized(false) { Initialize(file, isIndividual); }
// 0x10f03b0 _ZN2nn3atk6detail21WaveArchiveFileReader10InitializeEPKvb
void WaveArchiveFileReader::Initialize(const void* file, bool isIndividual) {
    if (file == nullptr) { return; } if (!IsValidFileHeader(file)) { return; }
    header = static_cast<const WaveArchiveFile::FileHeader*>(file); const WaveArchiveFile::InfoBlock* infoBlock = header->GetInfoBlock(); isInitialized = true; infoBlockBody = &infoBlock->body; loadTable = nullptr;
    if (isIndividual && HasIndividualLoadTable()) { loadTable = static_cast<IndividualLoadTable*>(const_cast<void*>(AddOffset(file, header->GetFileBlockOffset() + sizeof(u32)))); }
}
// 0x10f0460 _ZNK2nn3atk6detail21WaveArchiveFileReader22HasIndividualLoadTableEv
bool WaveArchiveFileReader::HasIndividualLoadTable() const { if (!isInitialized) { return false; } return *static_cast<const u32*>(AddOffset(header, header->GetFileBlockOffset())) == SignatureWarcTable; }
// 0x10f04b0 _ZN2nn3atk6detail21WaveArchiveFileReader8FinalizeEv
void WaveArchiveFileReader::Finalize() { if (isInitialized) { header = nullptr; infoBlockBody = nullptr; loadTable = nullptr; isInitialized = false; } }
// 0x10f04d0 _ZN2nn3atk6detail21WaveArchiveFileReader19InitializeFileTableEv
void WaveArchiveFileReader::InitializeFileTable() { for (u32 i = 0; i < GetWaveFileCount(); i++) { loadTable->waveFile[i] = nullptr; } }
// 0x10f0510 _ZNK2nn3atk6detail21WaveArchiveFileReader16GetWaveFileCountEv
u32 WaveArchiveFileReader::GetWaveFileCount() const { if (!isInitialized) { return 0; } return infoBlockBody->GetWaveFileCount(); }
// 0x10f0530 _ZNK2nn3atk6detail21WaveArchiveFileReader11GetWaveFileEj
const void* WaveArchiveFileReader::GetWaveFile(u32 index) const {
    if (!isInitialized) { return nullptr; } if (index >= infoBlockBody->GetWaveFileCount()) { return nullptr; }
    if (loadTable != nullptr) { return loadTable->waveFile[index]; }
    const u32 offset = infoBlockBody->GetOffsetFromFileBlockBody(index); return AddOffset(header->GetFileBlock()->body, offset);
}
// 0x10f05a0 _ZNK2nn3atk6detail21WaveArchiveFileReader15GetWaveFileSizeEj
u32 WaveArchiveFileReader::GetWaveFileSize(u32 index) const { if (!isInitialized) { return 0; } return infoBlockBody->GetSize(index); }
// 0x10f05d0 _ZNK2nn3atk6detail21WaveArchiveFileReader29GetWaveFileOffsetFromFileHeadEj
u32 WaveArchiveFileReader::GetWaveFileOffsetFromFileHead(u32 index) const { if (!isInitialized) { return 0; } return header->GetFileBlockOffset() + sizeof(WaveArchiveFile::BlockHeader) + infoBlockBody->GetOffsetFromFileBlockBody(index); }
// 0x10f0620 _ZN2nn3atk6detail21WaveArchiveFileReader11SetWaveFileEjPKv
const void* WaveArchiveFileReader::SetWaveFile(u32 index, const void* address) {
    if (!isInitialized) { return nullptr; } if (loadTable == nullptr) { return nullptr; } if (index >= GetWaveFileCount()) { return nullptr; }
    const void* old = loadTable->waveFile[index]; loadTable->waveFile[index] = address; return old;
}
} } }
