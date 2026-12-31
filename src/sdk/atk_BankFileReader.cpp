// nn::atk::detail::BankFileReader: which wave a key of an instrument plays. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveArchiveFile.h"
namespace nn { namespace atk { namespace detail {
namespace {
inline bool IsValidFileHeader(const void* file) {
    const FileUtil::BinaryFileHeader& header = *static_cast<const FileUtil::BinaryFileHeader*>(file);
    if (header.signature != 0x4b4e4246) { return false; }
    if (static_cast<s16>(header.byteOrder) != static_cast<s16>(0xfeff)) { return false; }
    return header.version == 0x10000;
}
}
// 0x10f2ce0 _ZN2nn3atk6detail14BankFileReaderC2Ev
BankFileReader::BankFileReader() : header(nullptr), infoBlockBody(nullptr), isInitialized(false) {}
// 0x10f2cf0 _ZN2nn3atk6detail14BankFileReaderC2EPKv
BankFileReader::BankFileReader(const void* file) : header(nullptr), infoBlockBody(nullptr), isInitialized(false) { Initialize(file); }
// 0x10f2d80 _ZN2nn3atk6detail14BankFileReader10InitializeEPKv
void BankFileReader::Initialize(const void* file) {
    if (file == nullptr) { return; } if (!IsValidFileHeader(file)) { return; }
    header = static_cast<const BankFile::FileHeader*>(file); const BankFile::InfoBlock* block = header->GetInfoBlock(); if (block->header.signature != 0x4f464e49) { return; }
    infoBlockBody = &block->body; isInitialized = true;
}
// 0x10f2e00 _ZN2nn3atk6detail14BankFileReader8FinalizeEv
void BankFileReader::Finalize() { if (isInitialized) { header = nullptr; infoBlockBody = nullptr; isInitialized = false; } }
// 0x10f2e20 _ZNK2nn3atk6detail14BankFileReader22ReadVelocityRegionInfoEPNS1_18VelocityRegionInfoEiii
bool BankFileReader::ReadVelocityRegionInfo(VelocityRegionInfo* info, int programNo, int key, int velocity) const {
    if (!isInitialized) { return false; } if (programNo < 0) { return false; }
    if (programNo >= static_cast<int>(infoBlockBody->GetInstrumentTable().count)) { return false; }
    const BankFile::Instrument* instrument = infoBlockBody->GetInstrument(programNo); if (instrument == nullptr) { return false; }
    const BankFile::KeyRegion* keyRegion = instrument->GetKeyRegion(key); if (keyRegion == nullptr) { return false; }
    const BankFile::VelocityRegion* region = keyRegion->GetVelocityRegion(velocity); if (region == nullptr) { return false; }
    const Util::WaveId* id = infoBlockBody->GetWaveId(region->waveIdTableIndex); if (id == nullptr) { return false; } if (id->waveIndex == 0xffffffff) { return false; }
    info->waveArchiveId = id->waveArchiveId; info->waveIndex = id->waveIndex;
    const BankFile::RegionParameter* parameter = region->GetRegionParameter();
    if (parameter != nullptr) {
        info->originalKey = parameter->originalKey; info->volume = parameter->volume; info->pan = parameter->pan; info->pitch = parameter->pitch; info->isIgnoreNoteOff = parameter->isIgnoreNoteOff; info->keyGroup = parameter->keyGroup; info->interpolationType = parameter->interpolationType; info->adshrCurve = parameter->adshrCurve;
    } else {
        info->originalKey = region->GetOriginalKey(); info->volume = region->GetVolume(); info->pan = region->GetPan(); info->pitch = region->GetPitch(); info->isIgnoreNoteOff = region->IsIgnoreNoteOff(); info->keyGroup = region->GetKeyGroup(); info->interpolationType = region->GetInterpolationType(); info->adshrCurve = region->GetAdshrCurve();
    }
    return true;
}
// 0x10f2fc0 _ZNK2nn3atk6detail14BankFileReader14GetWaveIdTableEv
const Util::WaveIdTable* BankFileReader::GetWaveIdTable() const { if (!isInitialized) { return nullptr; } return &infoBlockBody->GetWaveIdTable(); }
} } }
