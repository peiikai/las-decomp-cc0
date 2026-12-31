// nn::atk::detail::WaveSoundFileReader: reads the file "FWSD". The names are guesses, after the public library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundFile.h"
namespace nn { namespace atk { namespace detail {
namespace {
inline bool IsValidFileHeader(const void* file) {
    const WaveSoundFile::FileHeader& header = *static_cast<const WaveSoundFile::FileHeader*>(file);
    if (header.signature != 0x44535746) return false;
    if (header.byteOrder != static_cast<s16>(0xfeff)) return false;
    return header.version >= 0x10000 && header.version <= 0x10100;
}
}
// 0x1110210 _ZN2nn3atk6detail19WaveSoundFileReaderC2EPKv
WaveSoundFileReader::WaveSoundFileReader(const void* file) : header(nullptr), body(nullptr) {
    if (!IsValidFileHeader(file)) return;
    header = static_cast<const WaveSoundFile::FileHeader*>(file);
    const WaveSoundFile::InfoBlock* block = header->GetInfoBlock(); if (block == nullptr) return;
    if (block->header.kind != 0x4f464e49) return;
    body = &block->body;
}
// 0x1110370 _ZNK2nn3atk6detail19WaveSoundFileReader12ReadNoteInfoEPNS1_17WaveSoundNoteInfoEjj
bool WaveSoundFileReader::ReadNoteInfo(WaveSoundNoteInfo* info, u32 index, u32 noteIndex) const {
    const WaveSoundFile::NoteInfo& src = body->GetWaveSoundData(index).GetNoteInfo(noteIndex);
    const Util::WaveId* id = body->GetWaveIdTable().Get(src.waveIdTableIndex); if (id == nullptr) return false;
    info->waveArchiveId = id->waveArchiveId; info->waveIndex = id->waveIndex; info->pitch = src.GetPitch(); info->curve = src.GetAdshrCurve();
    info->originalKey = src.GetOriginalKey(); info->pan = src.GetPan(); info->surroundPan = src.GetSurroundPan(); info->volume = src.GetVolume(); return true;
}
} } }
