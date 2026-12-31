// nn::atk::detail::driver::AdvancedWaveSoundPlayer: starts the clips of up to four tracks at their times and passes the parameters on.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_AdvancedWaveSound.h"
namespace nn { namespace atk { namespace detail {
namespace driver {
// 0x10e8740 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayerC2Ev
AdvancedWaveSoundPlayer::AdvancedWaveSoundPlayer() : file(nullptr), waveArchive(nullptr), time(0), isPrepared(false), isInitialized(false), isRegistered(false) {}
// 0x10e87a0 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayerD2Ev
// 0x10e87f0 _ZThn192_N2nn3atk6detail6driver23AdvancedWaveSoundPlayerD1Ev
// 0x10e8850 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayerD0Ev
// 0x10e88b0 _ZThn192_N2nn3atk6detail6driver23AdvancedWaveSoundPlayerD0Ev
AdvancedWaveSoundPlayer::~AdvancedWaveSoundPlayer() { Finalize(); }
// 0x10e8910 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer10InitializeEPv
void AdvancedWaveSoundPlayer::Initialize(void* receiver) { if (!isInitialized) { BasicSoundPlayer::Initialize(receiver); isInitialized = true; } isPrepared = false; }
// 0x10e8960 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer8FinalizeEv
void AdvancedWaveSoundPlayer::Finalize() {
    Finish();
    if (isActive) {
        SetActive(false); const int trackCount = info.trackCount;
        for (int i = 0; i < trackCount; i++) { for (int j = 0; j < info.track[i].clipCount; j++) { Channel* channel = track[i].clip[j].channel; if (channel != nullptr) { if (channel->IsActive()) { channel->NoteRelease(); } track[i].clip[j].channel = nullptr; } } }
    }
    if (isInitialized) { FreePlayerHeap(); isInitialized = false; }
}
// 0x10e8a60 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer5StartEv
void AdvancedWaveSoundPlayer::Start() { isStarted = true; }
// 0x10e8a70 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer4StopEv
void AdvancedWaveSoundPlayer::Stop() { Finish(); }
// 0x10e8ac0 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer5PauseEb
void AdvancedWaveSoundPlayer::Pause(bool b) { isPaused = b; }
// 0x10e8ad0 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer7PrepareERKNS3_16PrepareParameterE
void AdvancedWaveSoundPlayer::Prepare(const PrepareParameter& parameter) {
    if (isActive) { Finish(); }
    waveArchiveId = parameter.waveArchiveId; updateType = parameter.updateType; file = parameter.file; waveArchive = parameter.waveArchive;
    SetActive(true); if (!isRegistered) { SoundThread::GetInstance().RegisterPlayerCallback(this); isRegistered = true; }
    time = 0; const AdvancedWaveSoundFileReader reader(file);
    if (!reader.ReadWaveSoundInfo(&info)) { Finish(); return; }
    const int trackCount = info.trackCount; isTrackStarted = false;
    for (int i = 0; i < trackCount; i++) { track[i].isFinished = false; const int clipCount = info.track[i].clipCount; for (int j = 0; j < clipCount; j++) { track[i].clip[j].isStarted = false; track[i].clip[j].channel = nullptr; } }
    isPrepared = true;
}
// 0x10e8cb0 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer12UpdateTracksEv
bool AdvancedWaveSoundPlayer::UpdateTracks() {
    bool isAllFinished = true; const int trackCount = info.trackCount;
    for (int i = 0; i < trackCount; i++) {
        bool isTrackFinished = true;
        for (int j = 0; j < info.track[i].clipCount; j++) {
            const AdvancedWaveSoundInfo::Clip& clip = info.track[i].clip[j]; ClipState& state = track[i].clip[j];
            if (!state.isStarted) { isTrackFinished = false; if (clip.position * 1000 < static_cast<u32>(time)) { StartClip(&state, clip); } if (!state.isStarted) { continue; } }
            if (state.channel == nullptr) { continue; }
            if (state.channel->IsActive()) {
                Channel* channel = state.channel; const int rest = static_cast<int>(static_cast<u32>(channel->length) - 5); isTrackFinished = false;
                if (rest <= 0) { channel->Stop(); }
                else {
                    channel->length = rest; channel->SetUserVolume(param.volume * (clip.volume / 255.0f)); channel->SetUserPitchRatio(param.pitch * clip.pitch);
                    const float offset = (static_cast<int>(clip.pan) - 64) / 64.0f; ChannelOutputParameter output = param.output; output.pan += offset; channel->SetOutputParameter(output); channel->SetPanMode(param.panMode); channel->SetPanCurve(param.panCurve); continue;
                }
            }
            state.channel = nullptr;
        }
        isAllFinished &= isTrackFinished;
    }
    time += 5000; return isAllFinished;
}
// 0x10e8ee0 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer9StartClipEPNS3_9ClipStateERKNS1_21AdvancedWaveSoundInfo4ClipE
bool AdvancedWaveSoundPlayer::StartClip(ClipState* state, const AdvancedWaveSoundInfo::Clip& clip) {
    const WaveArchiveFileReader archive(waveArchive, false); const void* wave = archive.GetWaveFile(clip.waveIndex); if (wave == nullptr) { return false; }
    WaveInfo waveInfo; const WaveFileReader reader(wave, 0); if (!reader.ReadWaveInfo(&waveInfo, nullptr)) { return false; }
    Channel* channel = Channel::Alloc(waveInfo.channelCount < 2 ? waveInfo.channelCount : 2, 128, nullptr, this); if (channel == nullptr) { return false; }
    channel->SetPriority(updateType); channel->SetOutputReceiver(outputReceiver); channel->Start(waveInfo, clip.duration, static_cast<u32>(clip.startOffset * static_cast<s64>(waveInfo.sampleRate) / 1000), false);
    state->channel = channel; state->isStarted = true; return true;
}
// 0x10e9000 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer24OnUpdateFrameSoundThreadEj
// 0x10e9100 _ZThn192_N2nn3atk6detail6driver23AdvancedWaveSoundPlayer24OnUpdateFrameSoundThreadEj
void AdvancedWaveSoundPlayer::OnUpdateFrameSoundThread(u32) { if (isActive && isStarted && !isPaused) { if (UpdateTracks()) { Finish(); } } }
// 0x10e9070 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer42OnUpdateFrameSoundThreadWithAudioFrequencyEj
// 0x10e9170 _ZThn192_N2nn3atk6detail6driver23AdvancedWaveSoundPlayer42OnUpdateFrameSoundThreadWithAudioFrequencyEj
void AdvancedWaveSoundPlayer::OnUpdateFrameSoundThreadWithAudioFrequency(u32) { if (updateType == 0) { if (isActive && isStarted && !isPaused) { if (UpdateTracks()) { Finish(); } } } }
// 0x10e90f0 _ZN2nn3atk6detail6driver23AdvancedWaveSoundPlayer21OnShutdownSoundThreadEv
// 0x10e91f0 _ZThn192_N2nn3atk6detail6driver23AdvancedWaveSoundPlayer21OnShutdownSoundThreadEv
void AdvancedWaveSoundPlayer::OnShutdownSoundThread() { Stop(); }
}
} } }
