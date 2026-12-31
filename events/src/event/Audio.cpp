// "Audio" event system.
#include <algorithm>
#include "event/Handlers.h"
#include "game/AudioSystem.h"
#include "game/PanelDungeon.h"
#include "game/LoadManager.h"
#include "game/World.h"

namespace event {

bool countItem(int item, int count, int index);  // 0x08d1a30, placeholder name
void resetTimedMusic(bool resume);              // 0x00af560, placeholder name

namespace audio {

static inline unsigned toFrames(float seconds) { return static_cast<unsigned>(std::max(seconds, 0.0f) * gFramesPerSecond); }

// 0x0804c30 _ZN5event5audio19PlayOneshotSystemSEERKNS_9ActionArgE
ActionResult PlayOneshotSystemSE(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    float volume = arg.params().getFloat("volume");
    float pitch = arg.params().getFloat("pitch");
    AudioSystem::instance().playSystemSound(label, nullptr, volume, pitch);
    return {};
}

// 0x08057b0 _ZN5event5audio17PlayJingleNotWaitERKNS_9ActionArgE
ActionResult PlayJingleNotWait(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    float volume = arg.params().getFloat("volume");
    AudioSystem::instance().playJingle(label, true, 0, 0, volume);
    return {};
}

// 0x08058d0 _ZN5event5audio18PlayJingleTimeWaitERKNS_9ActionArgE
ActionResult PlayJingleTimeWait(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    float duration = arg.params().getFloat("duration");
    float volume = arg.params().getFloat("volume");
    AudioSystem::instance().playJingle(label, true, 0, 0, volume);
    return waitSeconds(duration);
}

// 0x0805a30 _ZN5event5audio7PlayBGMERKNS_9ActionArgE
ActionResult PlayBGM(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    float volume = arg.params().getFloat("volume");
    std::shared_ptr<Zone> zone = World::instance().mZone;
    bool isFixed = zone->mMusicFlags & Zone::NO_SPECIAL_MUSIC;
    bool isPowered = countItem(0x70, 1, -1) || countItem(0x6f, 1, -1);
    if (!isFixed && isPowered) {
        resetTimedMusic(false);
        AudioSystem::instance().playJingle(label, false, 0, 0, 0.2f);
    } else {
        AudioSystem::instance().playJingle(label, false, 0, 0, volume);
    }
    return {};
}

// 0x0805d30 _ZN5event5audio10StopAllBGMERKNS_9ActionArgE
ActionResult StopAllBGM(const ActionArg& arg) {
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    AudioSystem::instance().stopAllMusic(frames);
    return {};
}

// 0x0805e20 _ZN5event5audio7StopBGMERKNS_9ActionArgE
ActionResult StopBGM(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    AudioSystem::instance().mMusic.stop(label, frames);
    return {};
}

// 0x0805f40 _ZN5event5audio7PrepareERKNS_9ActionArgE
// 0x0806370 _ZZN5event5audio7PrepareERKNS_9ActionArgEENK3$_0clEv
// 0x08062d0 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEED0Ev
// 0x08062e0 _ZNKSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEE7__cloneEv
// 0x0806320 _ZNKSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEE7__cloneEPNS0_6__baseISA_EE
// 0x0806340 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEE7destroyEv
// 0x0806350 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEE18destroy_deallocateEv
// 0x0806360 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEEclEv
// 0x0806250 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEED0Ev
// 0x0806260 _ZNKSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEE7__cloneEv
// 0x0806290 _ZNKSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEE7__cloneEPNS0_6__baseISA_EE
// 0x08062a0 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEE7destroyEv
// 0x08062b0 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEE18destroy_deallocateEv
// 0x08062c0 _ZNSt3__110__function6__funcIZN5event5audio7PrepareERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEEclEv
ActionResult Prepare(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    int kind = arg.params().getInt("kind");
    float volume = arg.params().getFloat("volume");
    if (!AudioSystem::instance().playJingle(label, kind == 1, 1, 0, volume)) return {};
    TaskManager& tasks = World::instance().mTasks;
    return tasks.wait(
        [label] { return LoadManager::instance().isIdle() || AudioSystem::instance().isPrepared(label); }, [] {}, false, TaskOptions());
}

// 0x08064b0 _ZN5event5audio11PlayZoneBGMERKNS_9ActionArgE
// 0x0806750 _ZNSt3__110__function6__funcIZN5event5audio11PlayZoneBGMERKNS2_9ActionArgEE3$_2NS_9allocatorIS7_EEFvvEED0Ev
// 0x0806760 _ZNKSt3__110__function6__funcIZN5event5audio11PlayZoneBGMERKNS2_9ActionArgEE3$_2NS_9allocatorIS7_EEFvvEE7__cloneEv
// 0x0806730 _ZNKSt3__110__function6__funcIZN5event5audio11PlayZoneBGMERKNS2_9ActionArgEE3$_2NS_9allocatorIS7_EEFvvEE7__cloneEPNS0_6__baseISA_EE
// 0x08067a0 _ZNSt3__110__function6__funcIZN5event5audio11PlayZoneBGMERKNS2_9ActionArgEE3$_2NS_9allocatorIS7_EEFvvEE7destroyEv
// 0x08067b0 _ZNSt3__110__function6__funcIZN5event5audio11PlayZoneBGMERKNS2_9ActionArgEE3$_2NS_9allocatorIS7_EEFvvEE18destroy_deallocateEv
// 0x08067c0 _ZNSt3__110__function6__funcIZN5event5audio11PlayZoneBGMERKNS2_9ActionArgEE3$_2NS_9allocatorIS7_EEFvvEEclEv
ActionResult PlayZoneBGM(const ActionArg& arg) {
    bool stopOther = arg.params().getBool("stopbgm");
    PanelDungeonManager& panel = PanelDungeonManager::instance();
    if (panel.mIsActive && panel.mMusic) {
        if (AudioTrack* track = AudioSystem::instance().playZoneMusic(stopOther)) {
            track->setOnStart([track] { track->pause(0); });
        }
        playPanelDungeonMusic(panel.mMusic);
    } else {
        AudioSystem::instance().playZoneMusic(stopOther);
    }
    return {};
}

// 0x08067e0 _ZN5event5audio12SetBGMVolumeERKNS_9ActionArgE
ActionResult SetBGMVolume(const ActionArg& arg) {
    float volume = arg.params().getFloat("volume");
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    if (AudioSystem::instance().mMusic.isJingleActive()) return {};
    AudioSystem::instance().mMusic.setVolume(volume, frames);
    return {};
}

// 0x08069d0 _ZN5event5audio11SetBGMPitchERKNS_9ActionArgE
ActionResult SetBGMPitch(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    float pitch = arg.params().getFloat("pitch");
    AudioSystem::instance().mMusic.setPitch(label, pitch);
    return {};
}

// 0x0806ae0 _ZN5event5audio17SetBGMTrackVolumeERKNS_9ActionArgE
ActionResult SetBGMTrackVolume(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    int track = arg.params().getInt("track");
    float volume = arg.params().getFloat("volume");
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    MusicPlayer& music = AudioSystem::instance().mMusic;
    music.setTrackVolume(AudioSystem::instance().findSoundId(label), volume, track, frames);
    return {};
}

// 0x0806da0 _ZN5event5audio10OnGameOverERKNS_9ActionArgE
ActionResult OnGameOver(const ActionArg&) {
    AudioSystem::instance().onGameOver();
    return {};
}

// 0x0806e40 _ZN5event5audio20PlayZoneBaseAmbienceERKNS_9ActionArgE
ActionResult PlayZoneBaseAmbience(const ActionArg&) {
    AudioSystem& system = AudioSystem::instance();
    system.playZoneAmbience(system.mZoneAmbience, 0, 1.0f);
    return {};
}

// 0x0806f10 _ZN5event5audio20StopZoneBaseAmbienceERKNS_9ActionArgE
ActionResult StopZoneBaseAmbience(const ActionArg&) {
    AudioSystem::instance().stopZoneAmbience();
    return {};
}

// 0x0806fb0 _ZN5event5audio13PlayZoneAudioERKNS_9ActionArgE
ActionResult PlayZoneAudio(const ActionArg&) {
    AudioSystem::instance().playZone();
    return {};
}

// 0x0807050 _ZN5event5audio13StopZoneAudioERKNS_9ActionArgE
ActionResult StopZoneAudio(const ActionArg&) {
    AudioSystem& system = AudioSystem::instance();
    system.stopZoneMusic();
    system.stopZoneAmbience();
    return {};
}

// 0x08079a0 _ZN5event5audio17WaitForEndPlayBgmERKNS_9ActionArgE
// 0x0807da0 _ZZN5event5audio17WaitForEndPlayBgmERKNS_9ActionArgEENK3$_3clEv
// 0x0807c60 _ZZN5event5audio17WaitForEndPlayBgmERKNS_9ActionArgEENK3$_4clEv
// 0x0807d00 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_3NS_9allocatorIS7_EEFbvEED0Ev
// 0x0807d10 _ZNKSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_3NS_9allocatorIS7_EEFbvEE7__cloneEv
// 0x0807d50 _ZNKSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_3NS_9allocatorIS7_EEFbvEE7__cloneEPNS0_6__baseISA_EE
// 0x0807d70 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_3NS_9allocatorIS7_EEFbvEE7destroyEv
// 0x0807d80 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_3NS_9allocatorIS7_EEFbvEE18destroy_deallocateEv
// 0x0807d90 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_3NS_9allocatorIS7_EEFbvEEclEv
// 0x0807bc0 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_4NS_9allocatorIS7_EEFvvEED0Ev
// 0x0807bd0 _ZNKSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_4NS_9allocatorIS7_EEFvvEE7__cloneEv
// 0x0807c10 _ZNKSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_4NS_9allocatorIS7_EEFvvEE7__cloneEPNS0_6__baseISA_EE
// 0x0807c30 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_4NS_9allocatorIS7_EEFvvEE7destroyEv
// 0x0807c40 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_4NS_9allocatorIS7_EEFvvEE18destroy_deallocateEv
// 0x0807c50 _ZNSt3__110__function6__funcIZN5event5audio17WaitForEndPlayBgmERKNS2_9ActionArgEE3$_4NS_9allocatorIS7_EEFvvEEclEv
ActionResult WaitForEndPlayBgm(const ActionArg& arg) {
    TaskManager& tasks = World::instance().mTasks;
    ore::StringView label = arg.params().getString("label");
    return tasks.wait(
        [label] {
            bool isPlaying = AudioSystem::instance().isPlaying(label);
            bool isWaiting = AudioSystem::instance().isWaiting(label);
            bool isStarting = AudioSystem::instance().isStarting(label);
            return !(isPlaying || isWaiting || isStarting);
        },
        [label] { AudioSystem::instance().mMusic.stop(label, 0); }, false, TaskOptions());
}

// 0x0808d70 _ZN5event5audio11SetSeVolumeERKNS_9ActionArgE
ActionResult SetSeVolume(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    float volume = arg.params().getFloat("volume");
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    AudioSystem::instance().setSoundVolume(label, volume, frames);
    return {};
}

// 0x0808ed0 _ZN5event5audio18PlayBaseAmbienceSeERKNS_9ActionArgE
ActionResult PlayBaseAmbienceSe(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    ore::StringView group = arg.params().getString("groupLabel");
    AudioSystem::instance().playAmbience(label, group);
    return {};
}

// 0x0808fd0 _ZN5event5audio6StopSEERKNS_9ActionArgE
ActionResult StopSE(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    if (AudioTrack* track = AudioSystem::instance().mSounds.find(label)) {
        track->setFadeFrames(frames);
        track->stop();
    }
    return {};
}

// 0x0809110 _ZN5event5audio22SetMountainDelayEffectERKNS_9ActionArgE
ActionResult SetMountainDelayEffect(const ActionArg&) {
    AudioSystem::instance().mEffects.setAux(6);
    return {};
}

// 0x08091b0 _ZN5event5audio16ClearDelayEffectERKNS_9ActionArgE
ActionResult ClearDelayEffect(const ActionArg&) {
    AudioSystem::instance().mEffects.clearAux(0);
    return {};
}

// 0x0809250 _ZN5event5audio21StopOtherThanSystemSEERKNS_9ActionArgE
ActionResult StopOtherThanSystemSE(const ActionArg& arg) {
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    AudioSystem::instance().stopSounds(frames);
    AudioSystem::instance().stopAllMusic(frames);
    return {};
}

// 0x08093a0 _ZN5event5audio11StopZoneBgmERKNS_9ActionArgE
ActionResult StopZoneBgm(const ActionArg&) {
    AudioSystem::instance().stopZoneMusic();
    return {};
}

// 0x0809440 _ZN5event5audio18StopWindAmbienceSEERKNS_9ActionArgE
ActionResult StopWindAmbienceSE(const ActionArg& arg) {
    unsigned frames = toFrames(arg.params().getFloat("duration"));
    AudioSystem::instance().stopWindAmbience(frames);
    AudioSystem::instance();
    gWindAmbienceStopped = true;
    return {};
}

// 0x0809590 _ZN5event5audio24CancelStopWindAmbienceSEERKNS_9ActionArgE
ActionResult CancelStopWindAmbienceSE(const ActionArg&) {
    AudioSystem::instance();
    gWindAmbienceStopped = false;
    return {};
}

// 0x0804d80 _ZN5event5audio10PlayJingleERKNS_9ActionArgE
// 0x0805600 _ZNSt3__110__function6__funcIZN5event5audio10PlayJingleERKNS2_9ActionArgEE3$_5NS_9allocatorIS7_EEFbvEEclEv
// 0x0805610 _ZZN5event5audio10PlayJingleERKNS_9ActionArgEENK3$_5clEv
ActionResult PlayJingle(const ActionArg& arg) {
    ore::StringView label = arg.params().getString("label");
    float volume = arg.params().getFloat("volume");
    auto isSkipped = std::make_shared<bool>(false);
    AudioSystem::instance().playJingle(label, true, 0, 0, volume);
    return World::instance().mTasks.wait(
        [label, isSkipped] {
            if (*isSkipped) return true;
            if (LoadManager::instance().isIdle()) return true;
            bool isPlaying = AudioSystem::instance().isPlaying(label);
            bool isWaiting = AudioSystem::instance().isWaiting(label);
            return !(isPlaying || isWaiting);
        },
        [isSkipped] { *isSkipped = true; }, false, TaskOptions());
}

// 0x08070f0 _ZN5event5audio18WaitSamplePositionERKNS_9ActionArgE
ActionResult WaitSamplePosition(const ActionArg& arg) {
    TaskManager& tasks = World::instance().mTasks;
    ore::StringView label = arg.params().getString("label");
    int position = arg.params().getInt("position");
    auto isSkipped = std::make_shared<bool>(false);
    return tasks.wait(
        [label, position, isSkipped] {
            if (*isSkipped) return true;
            return AudioSystem::instance().samplePosition(label) > position;
        },
        [isSkipped] { *isSkipped = true; }, false, TaskOptions());
}

}  // namespace audio
}  // namespace event
