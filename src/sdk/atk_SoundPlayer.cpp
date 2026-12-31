// nn::atk::SoundPlayer: counts the sounds of one player and drops the ones of low priority. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_BasicSound.h"
namespace nn { namespace atk {
using namespace detail;
// 0x10e55e0 _ZN2nn3atk11SoundPlayer12StopAllSoundEi
void SoundPlayer::StopAllSound(int fadeFrames) { for (SoundList::iterator it = sounds.begin(); it != sounds.end();) { SoundList::iterator current = it++; current->Stop(fadeFrames); } }
// 0x10e5630 _ZN2nn3atk11SoundPlayer6UpdateEv
void SoundPlayer::Update() {
    for (HeapList::iterator it = waitingHeaps.begin(); it != waitingHeaps.end();) {
        HeapList::iterator current = it++; if (current->state == PlayerHeap::State_TaskFinished) { PlayerHeap& heap = *current; waitingHeaps.erase(current); freeHeaps.push_back(heap); }
    }
    for (SoundList::iterator it = sounds.begin(); it != sounds.end();) { SoundList::iterator current = it++; current->Update(); }
    SortPriorityList(false);
}
// 0x10e56f0 _ZN2nn3atk11SoundPlayer16SortPriorityListEb
void SoundPlayer::SortPriorityList(bool isReverse) {
    if (priorityList.size() < 2) { return; }
    static PriorityList lists[128];
    while (!priorityList.empty()) { BasicSound& sound = *priorityList.begin(); priorityList.pop_front(); lists[sound.GetPlayerPriority()].push_back(sound); }
    for (int i = 0; i < 128; i++) {
        while (!lists[i].empty()) {
            if (isReverse) { BasicSound& sound = *PriorityList::at(lists[i].root.prev); lists[i].root.prev->Unlink(); priorityList.push_back(sound); }
            else { BasicSound& sound = *lists[i].begin(); lists[i].pop_front(); priorityList.push_back(sound); }
        }
    }
}
inline void SoundPlayer::InsertPriorityList(BasicSound* sound) {
    PriorityList::iterator it = priorityList.begin();
    for (; it != priorityList.end(); ++it) {
        if (isFirstComeBased) { if (sound->GetPlayerPriority() <= it->GetPlayerPriority()) { break; } } else { if (sound->GetPlayerPriority() < it->GetPlayerPriority()) { break; } }
    }
    priorityList.insert(it, *sound);
}
// 0x10e5ea0 _ZN2nn3atk11SoundPlayer14UpdatePriorityEPNS0_6detail10BasicSoundE
void SoundPlayer::UpdatePriority(BasicSound* sound) { RemovePriorityList(sound); InsertPriorityList(sound); }
// 0x10e5fc0 _ZN2nn3atk11SoundPlayer11AppendSoundEPNS0_6detail10BasicSoundE
bool SoundPlayer::AppendSound(BasicSound* sound) {
    const int priority = sound->GetPlayerPriority(); if (playableCount == 0) { return false; }
    while (GetPlayingSoundCount() >= playableCount) {
        BasicSound* drop = GetLowestPrioritySound(); if (isFirstComeBased) { if (priority <= drop->GetPlayerPriority()) { return false; } } else { if (priority < drop->GetPlayerPriority()) { return false; } }
        drop->Finalize();
    }
    sounds.push_back(*sound); InsertPriorityList(sound); sound->AttachSoundPlayer(this); return true;
}
// 0x10e6200 _ZN2nn3atk11SoundPlayer11RemoveSoundEPNS0_6detail10BasicSoundE
void SoundPlayer::RemoveSound(BasicSound* sound) { RemovePriorityList(sound); sounds.erase(sounds.iterator_to(*sound)); sound->DetachSoundPlayer(this); }
// 0x10e6270 _ZN2nn3atk11SoundPlayer21SetPlayableSoundCountEi
void SoundPlayer::SetPlayableSoundCount(int count) {
    playableCount = playableLimit < count ? playableLimit : count < 0 ? 0 : count;
    while (GetPlayingSoundCount() > playableCount) { GetLowestPrioritySound()->Finalize(); }
}
// 0x10e6320 _ZN2nn3atk11SoundPlayer12CanPlaySoundEi
bool SoundPlayer::CanPlaySound(int priority) {
    if (playableCount == 0) { return false; }
    if (GetPlayingSoundCount() >= playableCount) {
        BasicSound* drop = GetLowestPrioritySound(); if (isFirstComeBased) { if (priority <= drop->GetPlayerPriority()) { return false; } } else { if (priority < drop->GetPlayerPriority()) { return false; } }
    }
    return true;
}
// 0x10e6430 _ZN2nn3atk11SoundPlayer14FreePlayerHeapEPNS0_6detail10PlayerHeapE
void SoundPlayer::FreePlayerHeap(PlayerHeap* heap) { if (heap->state == PlayerHeap::State_TaskFinished) { freeHeaps.push_back(*heap); } else { waitingHeaps.push_back(*heap); } }
// 0x10e5060 _ZN2nn3atk11SoundHandle11DetachSoundEv
void SoundHandle::DetachSound() {
    if (IsAttachedSound()) { if (sound->handle == this) { sound->handle = nullptr; } if (sound->temporaryGeneralHandle == this) { sound->temporaryGeneralHandle = nullptr; } }
    if (sound != nullptr) { sound = nullptr; }
}
} }
