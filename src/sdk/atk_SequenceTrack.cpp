// nn::atk::detail::driver::SequenceTrack: one of the 16 tracks of a sequence sound. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
namespace {
template <class T> inline T Clamp(T value, T low, T high) { if (value > high) return high; if (value < low) return low; return value; }
inline void DetachChannel(Channel* channel) { channel->Stop(); channel->CallCallback(Channel::CallbackStatus_Stopped); channel->Free(); }
}
// 0x10fa750 _ZN2nn3atk6detail6driver13SequenceTrack16SetPlayerTrackNoEi
void SequenceTrack::SetPlayerTrackNo(int value) { playerTrackNo = value; }
// 0x10fa760 _ZN2nn3atk6detail6driver13SequenceTrackC2Ev
SequenceTrack::SequenceTrack() : isOpened(false), player(nullptr), channelList(nullptr) { InitializeParameter(); }
// OPEN 0x10fa800 _ZN2nn3atk6detail6driver13SequenceTrack19InitializeParameterEv: size 308 against 312, order in which the constant stores are merged
void SequenceTrack::InitializeParameter() {
    volume = 1.0f; pitch = 1.0f; panRange = 1.0f; output.volume = 1.0f; output.mixMode = 0; output.pan = 0.0f; output.surroundPan = 0.0f; for (int i = 0; i < 4; i++) { output.sends[i] = 0.0f; }
    param.baseAddress = nullptr; param.currentAddress = nullptr; param.isCompared = true; param.isNoteWait = true; param.isTie = false; param.isMonophonic = false; param.callStackDepth = 0; param.isMuted = false; param.isSilent = false; param.wait = 0; param.isNoteFinishWait = false; param.isPortamento = false; param.isDamper = false; param.bankIndex = 0; param.programNo = 0;
    for (int i = 0; i < LfoCount; i++) { param.lfo[i].Initialize(); param.lfoTarget[i] = 0; }
    param.velocityRange = 127; param.bendRange = DefaultBendRange; param.initialPan = 0; param.sweepPitch = 0.0f; param.volume.Initialize(127); param.volume2.Initialize(127); param.pan.Initialize(0); param.surroundPan.Initialize(0); param.pitchBend.Initialize(0);
    param.transpose = 0; param.priority = DefaultPriority; param.portamentoKey = DefaultKey; param.portamentoTime = 0; param.attack = -1; param.decay = -1; param.sustain = -1; param.release = -1; param.hold = 255; param.biquadType = 0; param.mainSend = 127; for (int i = 0; i < FxBusCount; i++) { param.fxSend[i] = 0; }
    param.lpfFrequency = 0.0f; param.biquadValue = 0.0f; param.outputLine = 0xffffffff;
    for (int i = 0; i < VariableCount; i++) { variables[i] = -1; }
    isMuteFixed = false;
}
// 0x10fa940 _ZN2nn3atk6detail6driver13SequenceTrackD2Ev
SequenceTrack::~SequenceTrack() { Close(); }
// 0x10fa9b0 _ZN2nn3atk6detail6driver13SequenceTrack5CloseEv
void SequenceTrack::Close() { ReleaseAllChannels(-1); FreeAllChannels(); isOpened = false; }
// OPEN 0x10faa10 _ZN2nn3atk6detail6driver13SequenceTrackD0Ev: like 0x10eac50, another word for the stop
// 0x10faa20 _ZN2nn3atk6detail6driver13SequenceTrack15SetSequenceDataEPKvi
void SequenceTrack::SetSequenceData(const void* data, int offset) { param.baseAddress = static_cast<const u8*>(data); param.currentAddress = param.baseAddress + offset; }
// 0x10faa30 _ZN2nn3atk6detail6driver13SequenceTrack4OpenEv
void SequenceTrack::Open() { param.isNoteFinishWait = false; param.callStackDepth = 0; param.wait = 0; isOpened = true; }
// 0x10faa50 _ZN2nn3atk6detail6driver13SequenceTrack18ReleaseAllChannelsEi
void SequenceTrack::ReleaseAllChannels(int release) {
    UpdateChannelParameter();
    for (Channel* channel = channelList; channel != nullptr; channel = channel->next) { if (channel->IsActive()) { if (release >= 0) { channel->envelope.SetRelease(static_cast<u8>(release)); } channel->NoteRelease(); } }
}
// 0x10faad0 _ZN2nn3atk6detail6driver13SequenceTrack15FreeAllChannelsEv
void SequenceTrack::FreeAllChannels() { for (Channel* channel = channelList; channel != nullptr; channel = channel->next) { channel->ClearCallback(); } channelList = nullptr; }
inline void UpdateChannelRelease(Channel* channel, const SequenceTrack::ParserTrackParam& param) { if (channel->length == 0 && channel->envelope.GetStatus() != CurveAdshr::Status_Release && !param.isDamper) { channel->NoteOff(); } }
// 0x10fab10 _ZN2nn3atk6detail6driver13SequenceTrack19UpdateChannelLengthEv
void SequenceTrack::UpdateChannelLength() {
    if (!isOpened) return;
    for (Channel* channel = channelList; channel != nullptr; channel = channel->next) {
        if (channel->length > 0) { channel->length--; } UpdateChannelRelease(channel, param);
        if (!channel->isAutoSweep) { channel->UpdateSweep(1); }
    }
}
// 0x10fabb0 _ZN2nn3atk6detail6driver13SequenceTrack13ParseNextTickEb
int SequenceTrack::ParseNextTick(bool isNoteOnEnabled) {
    if (!isOpened) return 0;
    param.volume.Update(); param.volume2.Update(); param.pan.Update(); param.surroundPan.Update(); param.pitchBend.Update();
    if (param.isNoteFinishWait) { if (channelList != nullptr) return 1; param.isNoteFinishWait = false; }
    if (param.wait > 0) { if (--param.wait > 0) return 1; }
    if (param.currentAddress != nullptr) {
        u32 count = 0; while (param.wait == 0 && !param.isNoteFinishWait) { if (count++ >= 10000) break; const ParseResult result = Parse(isNoteOnEnabled); if (result == ParseResult_Finish) return -1; }
    }
    return 1;
}
// 0x10fadb0 _ZN2nn3atk6detail6driver13SequenceTrack22UpdateChannelParameterEv
void SequenceTrack::UpdateChannelParameter() {
    if (!isOpened) return; Channel* channel = channelList; if (channel == nullptr) return;
    const int volumes = param.volume.GetValue() * param.volume2.GetValue() * player->GetParserParameter().volume.GetValue(); const float ratio = volumes / static_cast<float>(127 * 127 * 127);
    const float userVolume = ratio * ratio * volume * player->param.volume;
    const float userPitch = param.pitchBend.GetValue() / 128.0f * param.bendRange; const float userPitchRatio = player->param.pitch * pitch;
    const float lpfFrequency = param.lpfFrequency + player->param.lpfFrequency;
    int biquadType = param.biquadType; float biquadValue = param.biquadValue; if (player->param.biquadType != -1) { biquadType = player->param.biquadType; biquadValue = player->param.biquadValue; }
    u32 outputLine = player->param.outputLine; if (param.outputLine != 0xffffffff) { outputLine = param.outputLine; }
    const float pan = Clamp(param.pan.GetValue() / 63.0f, -1.0f, 1.0f) * panRange * player->GetPanRange();
    float surroundPan = param.surroundPan.GetValue() / 63.0f; surroundPan = Clamp(surroundPan, 0.0f, 2.0f);
    const float mainSend = param.mainSend / 127.0f - 1.0f; float fxSend[FxBusCount]; for (int i = 0; i < FxBusCount; i++) { fxSend[i] = param.fxSend[i] / 127.0f; }
    ChannelOutputParameter out = player->param.output; out.volume *= output.volume;
    for (int i = 0; i < 2; i++) { out.mix[i].front[0] *= output.mix[i].front[0]; out.mix[i].front[1] *= output.mix[i].front[1]; out.mix[i].rear[0] *= output.mix[i].rear[0]; out.mix[i].rear[1] *= output.mix[i].rear[1]; out.mix[i].center *= output.mix[i].center; out.mix[i].bass *= output.mix[i].bass; }
    out.pan += pan; out.pan += output.pan; out.surroundPan += surroundPan; out.surroundPan += output.surroundPan; for (int i = 0; i < 4; i++) { out.sends[i] += output.sends[i]; }
    out.sends[0] += mainSend; for (int i = 0; i < FxBusCount; i++) { out.sends[i + 1] += fxSend[i]; }
    for (; channel != nullptr; channel = channel->next) {
        channel->SetUserVolume(userVolume); channel->userPitch = userPitch; channel->SetUserPitchRatio(userPitchRatio); channel->SetUserLpfFrequency(lpfFrequency); channel->SetBiquadFilter(biquadType, biquadValue); channel->SetOutputLine(outputLine);
        for (int i = 0; i < LfoCount; i++) { channel->SetLfoParameter(param.lfo[i], i); channel->lfoTarget[i] = static_cast<Channel::LfoTarget>(param.lfoTarget[i]); }
        channel->SetOutputParameter(out); if (player->param.outputBusMix != nullptr) { channel->SetOutputBusMix(player->param.outputBusMix); }
    }
}
// 0x10fb2c0 _ZN2nn3atk6detail6driver13SequenceTrack16PauseAllChannelsEb
void SequenceTrack::PauseAllChannels(bool isPaused) { for (Channel* channel = channelList; channel != nullptr; channel = channel->next) { if (channel->IsActive() && channel->IsPaused() != isPaused) { channel->Pause(isPaused); } } }
// 0x10fb330 _ZN2nn3atk6detail6driver13SequenceTrack15ChannelCallbackEPNS2_7ChannelENS4_14CallbackStatusEPv
void SequenceTrack::ChannelCallback(Channel* dropped, Channel::CallbackStatus, void* argument) {
    SequenceTrack* track = static_cast<SequenceTrack*>(argument); if (track->player != nullptr) { track->player->ChannelCallback(dropped); }
    if (track->channelList == dropped) { track->channelList = dropped->next; return; }
    for (Channel* channel = track->channelList; channel->next != nullptr; channel = channel->next) { if (channel->next == dropped) { channel->next = dropped->next; return; } }
}
// 0x10fb3b0 _ZN2nn3atk6detail6driver13SequenceTrack7SetMuteENS2_12SequenceMuteE
void SequenceTrack::SetMute(SequenceMute mute) {
    if (isMuteFixed) return;
    switch (mute) {
    case SequenceMute_Off: param.isMuted = false; break;
    case SequenceMute_Release: ReleaseAllChannels(-1); FreeAllChannels(); param.isMuted = true; break;
    case SequenceMute_Stop: StopAllChannels(); param.isMuted = true; break;
    case SequenceMute_NoStop: param.isMuted = true; break;
    }
}
inline void SequenceTrack::StopAllChannels() { Channel* channel = channelList; while (channel != nullptr) { Channel* next = channel->next; DetachChannel(channel); channel = next; } channelList = nullptr; }
// 0x10fb4a0 _ZN2nn3atk6detail6driver13SequenceTrack10SetSilenceEbi
void SequenceTrack::SetSilence(bool isSilent, int fadeTime) {
    param.isSilent = isSilent;
    const int frames = static_cast<u32>(fadeTime + 4) / 5;
    for (Channel* channel = channelList; channel != nullptr; channel = channel->next) { channel->silence.SetTarget(isSilent ? 0 : 255, frames); }
}
// 0x10fb520 _ZN2nn3atk6detail6driver13SequenceTrack15SetBiquadFilterEif
void SequenceTrack::SetBiquadFilter(int type, float value) { param.biquadType = type; param.biquadValue = value; }
// 0x10fb530 _ZN2nn3atk6detail6driver13SequenceTrack12SetBankIndexEi
void SequenceTrack::SetBankIndex(int index) { param.bankIndex = index; }
// 0x10fb540 _ZN2nn3atk6detail6driver13SequenceTrack12SetTransposeEa
void SequenceTrack::SetTranspose(s8 value) { param.transpose = value; }
// 0x10fb550 _ZN2nn3atk6detail6driver13SequenceTrack16SetVelocityRangeEh
void SequenceTrack::SetVelocityRange(u8 value) { param.velocityRange = value; }
// 0x10fb560 _ZN2nn3atk6detail6driver13SequenceTrack13SetOutputLineEj
void SequenceTrack::SetOutputLine(u32 value) { param.outputLine = value; }
// 0x10fb570 _ZN2nn3atk6detail6driver13SequenceTrack13SetChannelMixEjif
void SequenceTrack::SetChannelMix(u32 channel, int index, float value) { output.mix[channel].front[index] = value; }
// 0x10fb590 _ZN2nn3atk6detail6driver13SequenceTrack11SetVariableEis
void SequenceTrack::SetVariable(int index, s16 value) { variables[index] = value; }
// 0x10fb5a0 _ZN2nn3atk6detail6driver13SequenceTrack11GetVariableEi
volatile s16* SequenceTrack::GetVariable(int index) { if (index < VariableCount) { return &variables[index]; } else { return nullptr; } }
// OPEN 0x10fb5c0 _ZN2nn3atk6detail6driver13SequenceTrack6NoteOnEiiib: the game loads the head of the channel list into a saved register, 2 words
Channel* SequenceTrack::NoteOn(int key, int velocity, int length, bool isTie) {
    SequenceSoundPlayer* const p = player; const int noteVelocity = velocity * param.velocityRange / 127; Channel* channel = nullptr;
    if (isTie) { channel = GetLastChannel(); if (channel != nullptr) { channel->key = key; channel->instrumentVolume = ConvertVelocityToVolume(noteVelocity); } }
    if (param.isMonophonic) {
        channel = GetLastChannel();
        if (channel != nullptr) { if (channel->envelope.GetStatus() == CurveAdshr::Status_Release) { DetachChannel(channel); channel = nullptr; } else { channel->key = key; channel->instrumentVolume = ConvertVelocityToVolume(noteVelocity); channel->length = length; } }
    }
    if (channel == nullptr) {
        NoteOnInfo info = { param.programNo, key, noteVelocity, isTie ? -1 : length, param.initialPan, p->GetParserParameter().priority + param.priority, ChannelCallback, this, player->outputReceiver, player->GetUpdateType() };
        channel = player->NoteOn(param.bankIndex, info); if (channel == nullptr) return nullptr;
        if (channel->keyGroup != 0) { for (Channel* other = channelList; other != nullptr; other = other->next) { if (other->keyGroup == channel->keyGroup) { other->envelope.SetRelease(MuteReleaseValue); other->NoteRelease(); } } }
        channel->next = channelList; channelList = channel;
    }
    if (param.attack >= 0) { channel->envelope.SetAttack(static_cast<u8>(param.attack)); } if (param.decay >= 0) { channel->envelope.SetDecay(static_cast<u8>(param.decay)); }
    if (param.sustain >= 0) { channel->envelope.SetSustain(static_cast<u8>(param.sustain)); } if (param.release >= 0) { channel->envelope.SetRelease(static_cast<u8>(param.release)); } if (param.hold <= 127) { channel->envelope.SetHold(param.hold); }
    float sweepPitch = param.sweepPitch; if (param.isPortamento) { sweepPitch += param.portamentoKey - key; }
    if (param.portamentoTime == 0) { channel->SetSweepParameter(sweepPitch, length, false); }
    else { int sweepLength = param.portamentoTime * param.portamentoTime; sweepLength = static_cast<int>(sweepLength * (sweepPitch >= 0.0f ? sweepPitch : -sweepPitch)); sweepLength >>= 5; sweepLength *= 5; channel->SetSweepParameter(sweepPitch, sweepLength, true); }
    param.portamentoKey = key; channel->silence.SetTarget(param.isSilent ? 0 : 255, 0); channel->isPriorityFixed = player->IsReleasePriorityFix(); channel->SetPanMode(player->param.panMode); channel->SetPanCurve(player->param.panCurve);
    return channel;
}
} } } }
