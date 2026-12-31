// The music player: every function here works on the one player inside the sound system.
#include "game/AudioSystem.h"

// 0x009b3a0 _ZN11MusicPlayer9setVolumeEfj
void MusicPlayer::setVolume(float volume, unsigned frames) {
    for (const auto& it : gMusicPlayer.mTracks) {
        AudioTrack* track = it.get();
        if (track->mKind != 1 || !track->mStream) continue;
        track->mVolume = volume;
        track->mStream->setVolume(volume, frames);
    }
}

// 0x009b7b0 _ZN11MusicPlayer4stopERKN3ore10StringViewEj
void MusicPlayer::stop(const ore::StringView& label, unsigned frames) {
    unsigned id = SoundBank::instance().findId(label);
    for (const auto& track : gMusicPlayer.mTracks) {
        if (!track->mStream || id != track->mSoundId) continue;
        track->setFadeFrames(frames);
        track->stop();
    }
}

// 0x009c190 _ZN11MusicPlayer8setPitchERKN3ore10StringViewEf
void MusicPlayer::setPitch(const ore::StringView& label, float pitch) {
    setPitch(SoundBank::instance().findId(label), pitch);
}

// 0x009c260 _ZN11MusicPlayer8setPitchEjf
void MusicPlayer::setPitch(unsigned id, float pitch) {
    for (const auto& it : gMusicPlayer.mWaiting) {
        AudioTrack* track = it.get();
        if ((track->mStream ? track->mStream->mSoundId : -1) != id) continue;
        track->mPitch = pitch;
        if (track->mStream) track->mStream->setPitch(pitch);
    }
    for (const auto& it : gMusicPlayer.mTracks) {
        AudioTrack* track = it.get();
        if (!track->mStream || track->mStream->mSoundId != id) continue;
        track->mPitch = pitch;
        track->mStream->setPitch(pitch);
    }
}

// 0x009c330 _Z15setMusicVolumesPKNSt3__110unique_ptrI10AudioTrackNS_14default_deleteIS1_EEEES6_jifj
void setMusicVolumes(const std::unique_ptr<AudioTrack>* it, const std::unique_ptr<AudioTrack>* end, unsigned id, int track, float volume, unsigned frames) {
    for (; it != end; ++it) {
        AudioTrack* music = it->get();
        if (music->mStream && music->mStream->mSoundId == id) music->setTrackVolume(volume, track, frames);
    }
}

// 0x0806cf0 _ZN11AudioSystem11findSoundIdERKN3ore10StringViewE
unsigned AudioSystem::findSoundId(const ore::StringView& label) { return SoundBank::instance().findId(label); }
