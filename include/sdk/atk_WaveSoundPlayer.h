// nn::atk::detail::driver: the player for sounds of one wave (WaveSoundPlayer) and the loader of its data. The names are guesses after older sound libraries.
#pragma once
#include "sdk/atk_Task.h"
#include "sdk/atk_Channel.h"
#include "sdk/atk_Effect.h"
#include "sdk/atk_SoundDataManager.h"
#include "sdk/atk_WaveSoundFile.h"
namespace nn { namespace atk {
namespace detail {
class SoundArchiveFile;
struct DspAdpcmFile { u32 sampleCount, nibbleCount, sampleRate; u16 isLoop, format; u32 loopStart, loopEnd, currentAddress; AdpcmParameter parameter; u16 gain; AdpcmContext context, loopContext; u16 padding[11]; u8 data[1]; };   // the header that the public tools write in front of one ADPCM channel, 0x60 bytes
class DspAdpcmReader { public: DspAdpcmReader(); bool ReadWaveInfo(WaveInfo* info) const; const DspAdpcmFile* header; };   // 0x10f0b00, 0x10f0b10
struct WaveFile {                                                          // the file "FWAV"
    struct AdpcmInfo { AdpcmParameter parameter; AdpcmContext context, loopContext; }; struct AdpcmStart { AdpcmParameter parameter; AdpcmContext context; }; struct BlockHeader { u32 signature, size; };
    struct ChannelInfo { const void* GetSamplesAddress(const void* data) const; const AdpcmInfo& GetAdpcmInfo() const; FileUtil::Reference toSamples, toAdpcmInfo; };   // 0x10f0a90, 0x10f0aa0
    struct InfoBlockBody { const ChannelInfo& GetChannelInfo(u32 index) const; u8 encoding, isLoop, padding[2]; u32 sampleRate, loopStart, frameCount, originalLoopStart; FileUtil::ReferenceTable channelInfoTable; };   // 0x10f0a60
    struct InfoBlock { BlockHeader header; InfoBlockBody body; }; struct DataBlock { BlockHeader header; u8 body[1]; };
    struct FileHeader : FileUtil::BinaryFileHeader { const InfoBlock* GetInfoBlock() const; const DataBlock* GetDataBlock() const; FileUtil::ReferenceWithSize block[2]; };   // 0x10f09b0, 0x10f0a00
};
class WaveFileReader {                                                     // 0x10f0690, 0x28 bytes
public:
    WaveFileReader(const void* file, u8 type); bool ReadWaveInfo(WaveInfo* info, const void* data) const;   // 0x10f0690, 0x10f0780
    const WaveFile::FileHeader* header; const WaveFile::InfoBlockBody* infoBlockBody; const void* dataBlockBody; DspAdpcmReader dspAdpcmReader; s8 type;
};
struct WaveSoundInfo { float pitch; AdshrCurve curve; u8 pan, surroundPan, mainSend, fxSend[3], lpfFrequency, biquadType, biquadValue; };
class PlayerHeap;
struct PlayerParamSet { float volume, pitch, lpfFrequency, biquadValue; s8 biquadType; int panMode, panCurve; u32 outputLine; driver::ChannelOutputParameter output; OutputBusMix* outputBusMix; void* p78; };   // 0x80 bytes
namespace driver { struct Slot; }
const void* GetWaveFile(const void* file, u32 index, const SoundArchive* archive, const FileManager* files); struct ReportArgument { explicit ReportArgument(u32 value) : id(value) {} ReportArgument(const ReportArgument& other) : id(other.id) {} alignas(8) u32 id; };
void Report(int code, ReportArgument argument); void Report(int code, const ReportArgument* argument);   // 0x110b0b0, 0x10e7470
namespace driver {
class BasicSoundPlayer {                                                   // table 0x1c94200, 0xc0 bytes
public:
    BasicSoundPlayer(); virtual ~BasicSoundPlayer() { os::FinalizeEvent(&event); } virtual void Initialize(void* receiver); virtual void Finalize(); virtual void Start() = 0; virtual void Stop() = 0; virtual void Pause(bool isPaused) = 0;   // 0x10eac70, 0x10ead00
    virtual void SetActive(bool b); void FreePlayerHeap(); void SetBiquadFilter(int type, float value);                                                     // 0x10e8ff0, 0x10ead40, 0x10ead80
    void SetVolume(float value) { param.volume = value; } void SetPitch(float value) { param.pitch = value; } void SetLpfFrequency(float value) { param.lpfFrequency = value; } void SetOutputLine(u32 value) { param.outputLine = value; }
    void SetPanMode(int value) { param.panMode = value; } void SetPanCurve(int value) { param.panCurve = value; } void SetOutputParameter(const ChannelOutputParameter& value) { param.output = value; }
    void SetBusSend(int bus, float value) { if (param.outputBusMix != nullptr && param.outputBusMix->HasSends()) { param.outputBusMix->SetSend(bus, value); } }
    void SetBusMixEnabled(bool b) { if (param.outputBusMix != nullptr && param.outputBusMix->IsMixUsed()) { param.outputBusMix->SetEnabled(b); } }
    void SetBusMix(const void* volumes) { if (param.outputBusMix != nullptr && param.outputBusMix->IsMixUsed()) { SetBusMixVolumes(param.outputBusMix, volumes); } }
    void SetBusMixUsed(int bus, bool b) { if (param.outputBusMix != nullptr && param.outputBusMix->IsMixUsed()) { param.outputBusMix->SetUsed(bus, b); } }
    void SetBusMasterVolume(float value) { if (param.outputBusMix != nullptr && param.outputBusMix->HasVolumes()) { param.outputBusMix->SetMasterVolume(value); } }
    void SetBusVolumeUsed(bool b) { if (param.outputBusMix != nullptr && param.outputBusMix->HasVolumes()) { param.outputBusMix->SetVolumeUsed(b); } }
    void SetBusMute(int bus, u8 b) { if (param.outputBusMix != nullptr && param.outputBusMix->HasVolumes()) { param.outputBusMix->SetMute(bus, b); } }
    os::EventType event; void* outputReceiver; bool isActive, isStarted, isPaused, isFinished, p3c; PlayerParamSet param;   // 8, 0x30, 0x38, 0x40
};
struct WaveSoundLoadArg {                                                  // 0x30 bytes
    struct Item { Item() : fileId(0xffffffff), file(nullptr) {} u32 fileId; const void* file; };
    WaveSoundLoadArg() : archive(nullptr), manager(nullptr), slots(nullptr), index(0) {}
    const SoundArchive* archive; const SoundDataManager* manager; class SlotManager* slots; Item item; u32 index;
};
struct Slot : public SoundMemoryAllocatable { UNKNOWN(8, 0x28); u8 state; util::IntrusiveListNode link; };   // the heap of a player (PlayerHeap): state 0x28, link 0x30
class SlotManager { public: Slot* Alloc(); void Free(Slot* slot); };        // 0x10e63f0, 0x10e6430
class WaveSoundLoader {                                                    // 0x400 bytes
public:
    WaveSoundLoader() {} ~WaveSoundLoader();                                 // 0x1111760
    void Initialize(const WaveSoundLoadArg& arg); void Finalize(); bool TryLoad(); bool IsInUse();   // 0x11117b0, 0x1111840, 0x1111870, 0x11118e0
    class LoadTask : public Task {                                         // table 0x1c54228, 0xa0 bytes
    public:
        LoadTask() : waveSoundFile(nullptr), waveFile(nullptr) {} virtual void Execute(TaskProfileLogger& logger);   // 0x1111930
        WaveSoundLoadArg arg; const void* waveSoundFile; const void* waveFile; Slot* slot; SoundArchiveLoader* loader; bool isSuccess;
    };
    class FreeTask : public Task { public: FreeTask() {} virtual void Execute(TaskProfileLogger& logger); WaveSoundLoadArg arg; Slot* slot; SoundArchiveLoader* loader; };   // table 0x1c54268, 0x88 bytes
    LoadTask loadTask; FreeTask freeTask; SoundArchiveLoader loader; util::IntrusiveListNode link;   // 0, 0xa0, 0x128, 0x3f0
};
class WaveSoundLoaderManager : public SoundThread::SoundFrameCallback {    // table 0x1c542a8
public:
    WaveSoundLoader* Alloc() { if (freeList.empty()) return nullptr; WaveSoundLoader& loader = *freeList.begin(); freeList.erase(freeList.iterator_to(loader)); return &loader; }
    void Free(WaveSoundLoader* loader) { if (loader->IsInUse()) busyList.push_back(*loader); else freeList.push_back(*loader); }
    void Create(void* p, size_t n, int count) { WaveSoundLoader* loader = static_cast<WaveSoundLoader*>(p); for (int i = 0; i < count; ++i) { freeList.push_back(*new (loader) WaveSoundLoader()); ++loader; } buffer = static_cast<WaveSoundLoader*>(p); size = n; }
    void Destroy() {
        while (!busyList.empty()) os::SleepThread(TimeSpan::FromMilliSeconds(5));
        const int count = static_cast<int>(size / sizeof(WaveSoundLoader)); WaveSoundLoader* p = buffer; for (int i = 0; i < count; ++i) { p->~WaveSoundLoader(); ++p; } freeList.clear();
    }
    virtual void OnBeginSoundFrame();                                      // 0x1112b20
    typedef util::IntrusiveList<WaveSoundLoader, 0x3f0> LoaderList; WaveSoundLoader* buffer; size_t size; LoaderList freeList, busyList;   // 0x18, 0x20, 0x28, 0x38
};
class WaveSoundPlayer : public BasicSoundPlayer, public DisposeCallback, public SoundThread::PlayerCallback {   // tables 0x1c54108, 0x1c54178, 0x1c541a0
public:
    enum StartOffsetType { StartOffsetType_Sample, StartOffsetType_Millisecond }; enum State : u8 { State_None, State_Requested, State_Loading, State_Ready }; enum UpdateType { UpdateType_AudioFrame, UpdateType_GameFrame };
    struct Optional { bool IsReleaseEnabled() const { return flags & 1; } bool IsContextUsed() const { return flags & 2; } u32 flags; int release; bool isContextUsed; };   // 0x120?
    struct LoopInfo { bool IsLoopEnabled() const { return flags & 1; } u32 flags; bool isLoop; u8 reserved[11]; };
    struct StartInfo { int index; StartOffsetType offsetType; int offset, delayTime, delayCount; int p14; int release; bool isContextUsed; LoopInfo loop; int updateType; };
    WaveSoundPlayer(); virtual ~WaveSoundPlayer(); virtual void Initialize(void* receiver); virtual void Finalize(); virtual void Start(); virtual void Stop(); virtual void Pause(bool isPaused);   // 0x1110920, 0x1110c00, 0x1110c90, 0x1110f80, 0x1110f90, 0x1110fe0
    virtual void InvalidateData(const void* begin, const void* end); virtual void OnUpdateFrameSoundThread(u32 frames); virtual void OnUpdateFrameSoundThreadWithAudioFrequency(u32 frames); virtual void OnShutdownSoundThread();
    bool IsPrepared() const { return state > State_Loading; } void SetLoaderManager(WaveSoundLoaderManager* p) { loaderManager = p; }
    struct PrepareArg { const void* waveSoundFile; const void* waveFile; u8 waveType; };
    void Prepare(const StartInfo& info, const WaveSoundLoadArg& arg); void Prepare(const StartInfo& info, const PrepareArg& arg); void SetChannelPriority(int value); void SetReleasePriorityFixed(bool b);   // 0x1110ec0, 0x1110da0, 0x1111020, 0x1111030
private:
    void Finish() {
        isFinished = true; if (isRegistered) { SoundThread::GetInstance().UnregisterPlayerCallback(this); isRegistered = false; }
        if (isStarted) isStarted = false;
    }
    void Update(); bool StartChannel(); void UpdateChannel(); static void ChannelCallback(Channel* channel, Channel::CallbackStatus status, void* argument);   // 0x1111110, 0x11112e0, 0x11114b0, 0x11116e0
    bool isChannelStarted, isPriorityFixed; u8 priority, waveType; float panRange; const void* waveSoundFile; const void* waveFile; int index; StartOffsetType offsetType; s64 offset;   // 0xf0, 0xf4, 0xf8, 0x100, 0x108, 0x10c, 0x110
    int delayCount; int release; u32 optionFlags; bool isContextUsed; LoopInfo loop; CurveLfoParameter lfo;    // 0x118, 0x11c, 0x120, 0x124, 0x128, 0x138
    WaveSoundInfo waveSoundInfo; Channel* channel; int updateType; State state; bool isHeapUsed, isRegistered; WaveSoundLoaderManager* loaderManager; WaveSoundLoader* loader; WaveSoundLoadArg loadArg;   // 0x148, 0x160, 0x168, 0x16c, 0x170, 0x178, 0x180
};
} } } }
