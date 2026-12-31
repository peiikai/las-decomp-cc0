// nn::atk::detail::ReadWaveArchiveFromBank (name ours): the wave archive that a bank file needs, and whether all its waves are loaded.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundPlayer.h"
#include "sdk/atk_FileManager.h"
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk { namespace detail {
// 0x110af90 _ZN2nn3atk6detail23ReadWaveArchiveFromBankEPNS1_8LoadItemEPbPKvRKNS0_12SoundArchiveERKNS1_11FileManagerE
WaveArchiveResult ReadWaveArchiveFromBank(LoadItem* waveArchive, bool* isIndividual, const void* bankFile, const SoundArchive& archive, const FileManager& files) {
    waveArchive->itemId = 0xffffffff; waveArchive->address = nullptr; *isIndividual = false;
    const BankFileReader bank(bankFile); const Util::WaveIdTable* const table = bank.GetWaveIdTable(); if (table == nullptr) return WaveArchiveResult_InvalidFile;
    if (table->count == 0) return WaveArchiveResult_Empty;
    const void* const file = files.GetFile(table->items[0].waveArchiveId); if (file == nullptr) return WaveArchiveResult_NotLoaded;
    SoundArchive::WaveArchiveInfo info; archive.ReadWaveArchiveInfo(table->items[0].waveArchiveId, &info);
    waveArchive->itemId = table->items[0].waveArchiveId; waveArchive->address = file; *isIndividual = info.isLoadIndividual;
    if (info.isLoadIndividual) { const WaveArchiveFileReader reader(file, true); for (u32 i = 0; i < table->count; i++) { if (!reader.IsLoaded(table->items[0].waveIndex)) return WaveArchiveResult_PartlyLoaded; } }
    return WaveArchiveResult_Success;
}
} } }
