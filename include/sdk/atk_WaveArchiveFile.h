// nn::atk::detail::WaveArchiveFile ("FWAR": many wave files in one) and BankFile ("FBNK"), and their readers. The names follow older sound libraries of the same family.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
#include "sdk/atk_WaveSoundFile.h"
namespace nn { namespace atk { namespace detail {
struct WaveArchiveFile {
    struct WaveFileInfo { FileUtil::ReferenceWithSize toFile; }; struct BlockHeader { u32 signature, size; };
    struct InfoBlockBody { u32 GetWaveFileCount() const { return table.count; } u32 GetSize(u32 index) const { return table.item[index].size; } u32 GetOffsetFromFileBlockBody(u32 index) const { return table.item[index].offset; } FileUtil::Table<FileUtil::ReferenceWithSize> table; };
    struct InfoBlock { BlockHeader header; InfoBlockBody body; }; struct FileBlock { BlockHeader header; u8 body[1]; };
    struct FileHeader : FileUtil::BinaryFileHeader {                       // 0x2c bytes
        const InfoBlock* GetInfoBlock() const; u32 GetInfoBlockOffset() const; const FileBlock* GetFileBlock() const; u32 GetFileBlockOffset() const;   // 0x10f0220, 0x10f0250, 0x10f0280, 0x10f02b0
        const FileUtil::ReferenceWithSize* GetReferenceBy(u16 typeId) const { for (int i = 0; i < 2; i++) { if (block[i].typeId == typeId) { return &block[i]; } } return nullptr; }
        FileUtil::ReferenceWithSize block[2];
    };
};
class WaveArchiveFileReader {                                              // 0x20 bytes
public:
    enum { SignatureWarcTable = 0x54415746 };                              // "FWAT" in front of the table with addresses of waves that were loaded one by one
    WaveArchiveFileReader(); WaveArchiveFileReader(const void* file, bool isIndividual); void Initialize(const void* file, bool isIndividual); void Finalize(); bool HasIndividualLoadTable() const;   // 0x10f02e0, 0x10f02f0, 0x10f03b0, 0x10f04b0, 0x10f0460
    void InitializeFileTable(); u32 GetWaveFileCount() const; const void* GetWaveFile(u32 index) const; u32 GetWaveFileSize(u32 index) const; u32 GetWaveFileOffsetFromFileHead(u32 index) const; const void* SetWaveFile(u32 index, const void* address);   // 0x10f04d0, 0x10f0510, 0x10f0530, 0x10f05a0, 0x10f05d0, 0x10f0620
    bool IsLoaded(u32 index) const { if (!isInitialized) { return false; } return GetWaveFile(index) != nullptr; }
    struct IndividualLoadTable { const void* waveFile[1]; };
    const WaveArchiveFile::FileHeader* header; const WaveArchiveFile::InfoBlockBody* infoBlockBody; IndividualLoadTable* loadTable; bool isInitialized;
};
struct BankFile {
    struct BlockHeader { u32 signature, size; };
    struct RegionParameter { u8 originalKey, padding1[3], volume, padding2[3], pan, padding3[3]; float pitch; bool isIgnoreNoteOff; u8 keyGroup, interpolationType, padding4; u32 adshrOffset; FileUtil::Reference toAdshrCurve; AdshrCurve adshrCurve; };   // what the sound tools write when all values are there
    struct VelocityRegion {                                                // 8 bytes, then the values of the flags
        const RegionParameter* GetRegionParameter() const; u8 GetOriginalKey() const; u8 GetVolume() const; u8 GetPan() const; float GetPitch() const; bool IsIgnoreNoteOff() const; u8 GetKeyGroup() const; u8 GetInterpolationType() const; const AdshrCurve& GetAdshrCurve() const;   // 0x10f3470, 0x10f3280, 0x10f32a0, 0x10f32c0, 0x10f32f0, 0x10f3320, 0x10f3360, 0x10f33a0, 0x10f33e0
        u32 waveIdTableIndex; FileUtil::BitFlag option;
    };
    struct KeyRegion { const VelocityRegion* GetVelocityRegion(u32 velocity) const; FileUtil::Reference toChunk; };   // 0x10f31a0
    struct Instrument { const KeyRegion* GetKeyRegion(u32 key) const; FileUtil::Reference toChunk; };                 // 0x10f30c0
    struct InfoBlockBody { const Util::WaveIdTable& GetWaveIdTable() const; const FileUtil::ReferenceTable& GetInstrumentTable() const; const Instrument* GetInstrument(int programNo) const; const Util::WaveId* GetWaveId(u32 index) const { const Util::WaveIdTable& table = GetWaveIdTable(); if (table.count <= index) { return nullptr; } return &table.items[index]; } FileUtil::Reference toWaveIdTable, toInstrumentTable; };   // 0x10f3050, 0x10f3060, 0x10f3070
    struct InfoBlock { BlockHeader header; InfoBlockBody body; };
    struct FileHeader : FileUtil::BinaryFileHeader { const InfoBlock* GetInfoBlock() const; FileUtil::ReferenceWithSize block[1]; };   // 0x10f2ff0
};
struct VelocityRegionInfo { u32 waveArchiveId, waveIndex; float pitch; AdshrCurve adshrCurve; u8 originalKey, volume, pan; bool isIgnoreNoteOff; u8 keyGroup, interpolationType; };   // 0x18 bytes
class BankFileReader {                                                     // 0x18 bytes
public:
    BankFileReader(); explicit BankFileReader(const void* file); void Initialize(const void* file); void Finalize(); const Util::WaveIdTable* GetWaveIdTable() const;   // 0x10f2ce0, 0x10f2cf0, 0x10f2d80, 0x10f2e00, 0x10f2fc0
    bool ReadVelocityRegionInfo(VelocityRegionInfo* info, int programNo, int key, int velocity) const;   // 0x10f2e20
    const BankFile::FileHeader* header; const BankFile::InfoBlockBody* infoBlockBody; bool isInitialized;
};
} } }
