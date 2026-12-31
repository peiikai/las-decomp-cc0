// nn::atk::detail::BankFile: the file "FBNK" with the instruments of a bank. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveArchiveFile.h"
namespace nn { namespace atk { namespace detail {
extern __attribute__((visibility("hidden"))) const AdshrCurve DefaultAdshrCurveOfBank;                       // 0x1706c57
namespace {
struct Direct { const void* Get() const { return AddOffset(this, toRegion.offset); } FileUtil::Reference toRegion; };
struct Index {                                                             // the upper end of each part, then the references
    const void* Get(u32 value) const {
        if (count == 0) { return nullptr; }
        for (u32 i = 0; i < count; i++) { if (border[i] >= value) { return AddOffset(this, GetReference(i).offset); } }
        return nullptr;
    }
    const FileUtil::Reference& GetReference(int index) const { return *static_cast<const FileUtil::Reference*>(AddOffset(this, util::AlignUp(count, 4) + sizeof(count) + index * sizeof(FileUtil::Reference))); }
    u32 count; u8 border[1];
};
struct Range { const void* Get(u32 value) const { if (value < min) { return nullptr; } if (value > max) { return nullptr; } return AddOffset(this, toRegion[value - min].offset); } u8 min, max, padding[2]; FileUtil::Reference toRegion[1]; };
inline const void* GetRegion(const FileUtil::Reference& ref, u32 value) {
    const u16 typeId = ref.typeId; const void* chunk = AddOffset(&ref, static_cast<u32>(ref.offset));
    switch (typeId) {
    case 0x6000: return static_cast<const Direct*>(chunk)->Get();
    case 0x6001: return static_cast<const Index*>(chunk)->Get(value);
    case 0x6002: return static_cast<const Range*>(chunk)->Get(value);
    default: return nullptr;
    }
}
}
// 0x10f2ff0 _ZNK2nn3atk6detail8BankFile10FileHeader12GetInfoBlockEv
const BankFile::InfoBlock* BankFile::FileHeader::GetInfoBlock() const { for (int i = 0; i < dataBlocks; ++i) { if (block[i].typeId == 0x5800) { if (block[i].offset == 0) { return nullptr; } return static_cast<const InfoBlock*>(AddOffset(this, block[i].offset)); } } return nullptr; }
// 0x10f3050 _ZNK2nn3atk6detail8BankFile13InfoBlockBody14GetWaveIdTableEv
const Util::WaveIdTable& BankFile::InfoBlockBody::GetWaveIdTable() const { return *static_cast<const Util::WaveIdTable*>(AddOffset(this, toWaveIdTable.offset)); }
// 0x10f3060 _ZNK2nn3atk6detail8BankFile13InfoBlockBody18GetInstrumentTableEv
const FileUtil::ReferenceTable& BankFile::InfoBlockBody::GetInstrumentTable() const { return *static_cast<const FileUtil::ReferenceTable*>(AddOffset(this, toInstrumentTable.offset)); }
// 0x10f3070 _ZNK2nn3atk6detail8BankFile13InfoBlockBody13GetInstrumentEi
const BankFile::Instrument* BankFile::InfoBlockBody::GetInstrument(int programNo) const {
    const FileUtil::ReferenceTable& table = *static_cast<const FileUtil::ReferenceTable*>(AddOffset(this, toInstrumentTable.offset));
    if (table.item[programNo].typeId != 0x5900) { return nullptr; } return static_cast<const Instrument*>(table.GetReferedItem(programNo));
}
// 0x10f30c0 _ZNK2nn3atk6detail8BankFile10Instrument12GetKeyRegionEj
const BankFile::KeyRegion* BankFile::Instrument::GetKeyRegion(u32 key) const { return static_cast<const KeyRegion*>(GetRegion(toChunk, key)); }
// 0x10f31a0 _ZNK2nn3atk6detail8BankFile9KeyRegion17GetVelocityRegionEj
const BankFile::VelocityRegion* BankFile::KeyRegion::GetVelocityRegion(u32 velocity) const { return static_cast<const VelocityRegion*>(GetRegion(toChunk, velocity)); }
// 0x10f3280 _ZNK2nn3atk6detail8BankFile14VelocityRegion14GetOriginalKeyEv
u8 BankFile::VelocityRegion::GetOriginalKey() const { u32 value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValue(0, &value)) { return static_cast<u8>(value); } return 60; }
// 0x10f32a0 _ZNK2nn3atk6detail8BankFile14VelocityRegion9GetVolumeEv
u8 BankFile::VelocityRegion::GetVolume() const { u32 value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValue(1, &value)) { return static_cast<u8>(value); } return 127; }
// 0x10f32c0 _ZNK2nn3atk6detail8BankFile14VelocityRegion6GetPanEv
u8 BankFile::VelocityRegion::GetPan() const { u32 value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValue(2, &value)) { return static_cast<u8>(value); } return 64; }
// 0x10f32f0 _ZNK2nn3atk6detail8BankFile14VelocityRegion8GetPitchEv
float BankFile::VelocityRegion::GetPitch() const { float value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValueF32(3, &value)) { return value; } return 1.0f; }
// 0x10f3320 _ZNK2nn3atk6detail8BankFile14VelocityRegion15IsIgnoreNoteOffEv
bool BankFile::VelocityRegion::IsIgnoreNoteOff() const { u32 value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValue(4, &value)) { return static_cast<u8>(value) != 0; } return false; }
// 0x10f3360 _ZNK2nn3atk6detail8BankFile14VelocityRegion11GetKeyGroupEv
u8 BankFile::VelocityRegion::GetKeyGroup() const { u32 value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValue(4, &value)) { return static_cast<u8>(value >> 8); } return 0; }
// 0x10f33a0 _ZNK2nn3atk6detail8BankFile14VelocityRegion20GetInterpolationTypeEv
u8 BankFile::VelocityRegion::GetInterpolationType() const { u32 value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValue(4, &value)) { return static_cast<u8>(value >> 16); } return 0; }
// 0x10f33e0 _ZNK2nn3atk6detail8BankFile14VelocityRegion13GetAdshrCurveEv
const AdshrCurve& BankFile::VelocityRegion::GetAdshrCurve() const { u32 value; if (reinterpret_cast<const Util::BitFlag&>(option).GetValue(9, &value)) { return reinterpret_cast<const Util::AdshrCurveReference*>(reinterpret_cast<const char*>(this) + value)->Get(); } return DefaultAdshrCurveOfBank; }
// 0x10f3470 _ZNK2nn3atk6detail8BankFile14VelocityRegion18GetRegionParameterEv
const BankFile::RegionParameter* BankFile::VelocityRegion::GetRegionParameter() const { if (option.flag == 0x21f) { return reinterpret_cast<const RegionParameter*>(this + 1); } return nullptr; }
} } }
