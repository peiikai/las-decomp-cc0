// nn::atk::detail::WaveSoundFile: the parts of the file "FWSD". The names are guesses, after the public library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundFile.h"
extern "C" void* memset(void*, int, size_t);
namespace nn { namespace atk { namespace detail {
extern __attribute__((visibility("hidden"))) const AdshrCurve DefaultAdshrCurve;                             // 0x170aa30
// 0x1110450 _ZNK2nn3atk6detail13WaveSoundFile10FileHeader12GetInfoBlockEv
const WaveSoundFile::InfoBlock* WaveSoundFile::FileHeader::GetInfoBlock() const {
    for (int i = 0; i < blockCount; ++i) if (blocks[i].typeId == 0x6800) { if (blocks[i].offset == 0) return nullptr; return reinterpret_cast<const InfoBlock*>(reinterpret_cast<const char*>(this) + blocks[i].offset); }
    return nullptr;
}
// 0x11104b0 _ZNK2nn3atk6detail13WaveSoundFile13InfoBlockBody16GetWaveSoundDataEj
const WaveSoundFile::WaveSoundData& WaveSoundFile::InfoBlockBody::GetWaveSoundData(u32 index) const {
    const Util::ReferenceTable& table = *reinterpret_cast<const Util::ReferenceTable*>(reinterpret_cast<const char*>(this) + toDataTable.offset);
    return *static_cast<const WaveSoundData*>(table.GetReferedItem(index, 0x4900));
}
// 0x1110520 _ZNK2nn3atk6detail13WaveSoundFile13WaveSoundData11GetNoteInfoEj
const WaveSoundFile::NoteInfo& WaveSoundFile::WaveSoundData::GetNoteInfo(u32 index) const {
    const Util::ReferenceTable& table = *reinterpret_cast<const Util::ReferenceTable*>(reinterpret_cast<const char*>(this) + toNoteTable.offset);
    return *static_cast<const NoteInfo*>(table.GetReferedItem(index, 0x4902));
}
// 0x11105b0 _ZNK2nn3atk6detail13WaveSoundFile13WaveSoundInfo8GetPitchEv
float WaveSoundFile::WaveSoundInfo::GetPitch() const { float value; if (options.GetValueF32(1, &value)) return value; return 1.0f; }
// 0x11105d0 _ZNK2nn3atk6detail13WaveSoundFile13WaveSoundInfo12GetSendValueEPhS4_h
void WaveSoundFile::WaveSoundInfo::GetSendValue(u8* mainSend, u8* fxSend, u8 fxSendCount) const {
    u32 value; const bool isValid = options.GetValue(8, &value); if (!isValid) { *mainSend = 127; for (int i = 0; i < fxSendCount; ++i) fxSend[i] = 0; return; } const Util::SendValue& p = *reinterpret_cast<const Util::SendValue*>(reinterpret_cast<const char*>(this) + value);*mainSend = p.mainSend; const int count = p.count < 3 ? p.count : 3; for (int i = 0; i < count; ++i) fxSend[i] = p.fxSend[i];
}
// 0x11106b0 _ZNK2nn3atk6detail13WaveSoundFile13WaveSoundInfo13GetAdshrCurveEv
const AdshrCurve& WaveSoundFile::WaveSoundInfo::GetAdshrCurve() const { u32 value; if (options.GetValue(9, &value)) return reinterpret_cast<const Util::AdshrCurveReference*>(reinterpret_cast<const char*>(this) + value)->Get(); return DefaultAdshrCurve; }
// 0x1110730 _ZNK2nn3atk6detail13WaveSoundFile13WaveSoundInfo19GetLowPassFrequencyEv
u8 WaveSoundFile::WaveSoundInfo::GetLowPassFrequency() const { u32 value; if (options.GetValue(2, &value)) return static_cast<u8>(value); return 64; }
// 0x1110760 _ZNK2nn3atk6detail13WaveSoundFile13WaveSoundInfo13GetBiquadTypeEv
u8 WaveSoundFile::WaveSoundInfo::GetBiquadType() const { u32 value; if (options.GetValue(2, &value)) return static_cast<u8>(value >> 8); return 0; }
// 0x1110790 _ZNK2nn3atk6detail13WaveSoundFile13WaveSoundInfo14GetBiquadValueEv
u8 WaveSoundFile::WaveSoundInfo::GetBiquadValue() const { u32 value; if (options.GetValue(2, &value)) return static_cast<u8>(value >> 16); return 0; }
// 0x11107e0 _ZNK2nn3atk6detail13WaveSoundFile8NoteInfo9GetVolumeEv
u8 WaveSoundFile::NoteInfo::GetVolume() const { u32 value; if (options.GetValue(1, &value)) return static_cast<u8>(value); return 96; }
// 0x1110800 _ZNK2nn3atk6detail13WaveSoundFile8NoteInfo6GetPanEv
u8 WaveSoundFile::NoteInfo::GetPan() const { u32 value; if (options.GetValue(2, &value)) return static_cast<u8>(value); return 64; }
// 0x1110830 _ZNK2nn3atk6detail13WaveSoundFile8NoteInfo14GetSurroundPanEv
u8 WaveSoundFile::NoteInfo::GetSurroundPan() const { u32 value; if (options.GetValue(2, &value)) return static_cast<u8>(value >> 8); return 0; }
// 0x1110860 _ZNK2nn3atk6detail13WaveSoundFile8NoteInfo8GetPitchEv
float WaveSoundFile::NoteInfo::GetPitch() const { float value; if (options.GetValueF32(3, &value)) return value; return 1.0f; }
// 0x1110890 _ZNK2nn3atk6detail13WaveSoundFile8NoteInfo13GetAdshrCurveEv
const AdshrCurve& WaveSoundFile::NoteInfo::GetAdshrCurve() const { u32 value; if (options.GetValue(9, &value)) return reinterpret_cast<const Util::AdshrCurveReference*>(reinterpret_cast<const char*>(this) + value)->Get(); return DefaultAdshrCurve; }
} } }
