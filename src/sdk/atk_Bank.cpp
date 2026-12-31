// nn::atk::detail::driver::Bank (name ours): starts a channel for a note with the wave and the envelope that a bank file gives for it.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x10fa570 _ZN2nn3atk6detail6driver4BankC2Ev
Bank::Bank() {}
// 0x10fa580 _ZN2nn3atk6detail6driver4BankD2Ev
Bank::~Bank() {}
// 0x10fa590 _ZN2nn3atk6detail6driver4Bank6NoteOnERKNS1_14BankFileReaderERKNS1_21WaveArchiveFileReaderERKNS2_10NoteOnInfoE
Channel* Bank::NoteOn(const BankFileReader& bank, const WaveArchiveFileReader& waveArchive, const NoteOnInfo& info) {
    VelocityRegionInfo region; if (!bank.ReadVelocityRegionInfo(&region, info.programNo, info.key, info.velocity)) return nullptr;
    const void* const file = waveArchive.GetWaveFile(region.waveIndex); WaveInfo waveInfo; const WaveFileReader reader(file, 0); if (!reader.ReadWaveInfo(&waveInfo, nullptr)) return nullptr;
    Channel* const channel = Channel::Alloc(waveInfo.channelCount < Channel::ChannelCount ? waveInfo.channelCount : Channel::ChannelCount, info.priority, info.callback, info.callbackArgument); if (channel == nullptr) return nullptr;
    channel->SetKey(info.key, region.originalKey); channel->instrumentVolume = ConvertVelocityToVolume(info.velocity); channel->SetInitialVolume(ConvertVelocityToVolume(region.volume)); channel->tune = region.pitch;
    channel->envelope.SetAttack(region.adshrCurve.attack); channel->envelope.SetHold(region.adshrCurve.hold); channel->envelope.SetDecay(region.adshrCurve.decay); channel->envelope.SetSustain(region.adshrCurve.sustain); channel->envelope.SetRelease(region.adshrCurve.release);
    channel->initialPan = (info.initialPan + region.pan - 64) / 63.0f; channel->keyGroup = region.keyGroup; channel->isNoteOffIgnored = region.isIgnoreNoteOff; channel->interpolation = region.interpolationType;
    channel->SetPriority(info.updateType); channel->SetOutputReceiver(info.outputReceiver); channel->Start(waveInfo, info.length, 0, false);
    return channel;
}
// 0x10fa730 _ZN2nn3atk6detail6driver23ConvertVelocityToVolumeEh
float ConvertVelocityToVolume(u8 velocity) { return velocity * (1.0f / 127.0f); }
} } } }
