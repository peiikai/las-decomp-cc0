// nn::atk::detail::WaveSoundFile: the file "FWSD" with the sounds of one wave each, and its reader. The names are guesses, after the public library.
#pragma once
#include "sdk/base.h"
namespace nn { namespace atk { namespace detail {
struct AdshrCurve { AdshrCurve() : attack(0), decay(0), sustain(0), hold(0), release(0) {} u8 attack, decay, sustain, hold, release; };
namespace Util {
struct Reference { u16 typeId; u16 padding; s32 offset; };
struct BitFlag {                                                           // a word that says which values follow it
    u32 GetTrueCount(int bit) const { u32 count = 0; if (!(flags & (1u << bit))) return 0; for (int i = 0; i <= bit; ++i) if (flags & (1u << i)) ++count; return count; }
    bool GetValue(int bit, u32* value) const { const u32 count = GetTrueCount(bit); if (count == 0) return false; *value = *(&flags + count); return true; }
    bool GetValueF32(int bit, float* value) const { return GetValue(bit, reinterpret_cast<u32*>(value)); }
    u32 flags;
};
struct ReferenceTable {
    const void* GetReferedItem(u32 index, u16 typeId) const { if (index >= count) return nullptr; if (items[index].typeId != typeId) return nullptr; return reinterpret_cast<const char*>(this) + items[index].offset; }
    u32 count; Reference items[1];
};
struct WaveId { u32 waveArchiveId, waveIndex; };
struct WaveIdTable { const WaveId* Get(u32 index) const { if (index >= count) return nullptr; return &items[index]; } u32 count; WaveId items[1]; };
struct AdshrCurveReference { const AdshrCurve& Get() const { return *reinterpret_cast<const AdshrCurve*>(reinterpret_cast<const char*>(this) + toCurve.offset); } Reference toCurve; };
struct SendValue { u8 mainSend, count, fxSend[1]; };
}
struct BlockHeader { u32 kind, size; };
struct WaveSoundFile {
    struct NoteInfo {
        const AdshrCurve& GetAdshrCurve() const; u8 GetOriginalKey() const; u8 GetPan() const; u8 GetSurroundPan() const; u8 GetVolume() const; float GetPitch() const;
        u32 waveIdTableIndex; Util::BitFlag options;
    };
    struct WaveSoundInfo {
        float GetPitch() const; void GetSendValue(u8* mainSend, u8* fxSend, u8 fxSendCount) const; const AdshrCurve& GetAdshrCurve() const;
        u8 GetLowPassFrequency() const; u8 GetBiquadType() const; u8 GetBiquadValue() const; Util::BitFlag options;
    };
    struct WaveSoundData { const NoteInfo& GetNoteInfo(u32 index) const; Util::Reference toInfo, toTrackTable, toNoteTable; };
    struct InfoBlockBody { const Util::WaveIdTable& GetWaveIdTable() const; const WaveSoundData& GetWaveSoundData(u32 index) const; Util::Reference toWaveIdTable, toDataTable; };
    struct InfoBlock { BlockHeader header; InfoBlockBody body; };
    struct FileHeader { struct Block { u16 typeId, padding; s32 offset; u32 size; }; const InfoBlock* GetInfoBlock() const; u32 signature; s16 byteOrder; u16 headerSize; u32 version, fileSize; u16 blockCount, reserved; Block blocks[1]; };
};
struct WaveSoundNoteInfo { u32 waveArchiveId, waveIndex; AdshrCurve curve; u8 originalKey, pan, surroundPan, volume; float pitch; };
struct WaveSoundInfo;
class WaveSoundFileReader {
public:
    explicit WaveSoundFileReader(const void* file); bool ReadWaveSoundInfo(struct WaveSoundInfo* info, u32 index) const; bool ReadNoteInfo(WaveSoundNoteInfo* info, u32 index, u32 noteIndex) const;
    const WaveSoundFile::FileHeader* header; const WaveSoundFile::InfoBlockBody* body;
};
} } }
