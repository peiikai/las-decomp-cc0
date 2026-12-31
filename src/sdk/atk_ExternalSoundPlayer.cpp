// nn::atk::detail::ExternalSoundPlayer and PlayerHeap. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_BasicSound.h"
namespace nn { namespace atk { namespace detail {
// 0x10eadc0 _ZN2nn3atk6detail19ExternalSoundPlayerC2Ev
ExternalSoundPlayer::ExternalSoundPlayer() : playableCount(1) {}
// 0x10eadf0 _ZN2nn3atk6detail19ExternalSoundPlayerD2Ev
// 0x10eae50 _ZN2nn3atk6detail19ExternalSoundPlayerD0Ev
ExternalSoundPlayer::~ExternalSoundPlayer() { for (SoundList::iterator it = sounds.begin(); it != sounds.end();) { SoundList::iterator current = it++; current->DetachExternalSoundPlayer(this); } }
// 0x10eaec0 _ZN2nn3atk6detail19ExternalSoundPlayer12StopAllSoundEi
void ExternalSoundPlayer::StopAllSound(int fadeFrames) { for (SoundList::iterator it = sounds.begin(); it != sounds.end();) { SoundList::iterator current = it++; current->Stop(fadeFrames); } }
// 0x10eaf10 _ZN2nn3atk6detail19ExternalSoundPlayer13PauseAllSoundEbi
void ExternalSoundPlayer::PauseAllSound(bool isPaused, int fadeFrames) { for (SoundList::iterator it = sounds.begin(); it != sounds.end();) { SoundList::iterator current = it++; current->Pause(isPaused, fadeFrames); } }
// 0x10eaf70 _ZN2nn3atk6detail19ExternalSoundPlayer8FinalizeEPNS0_10SoundActorE
void ExternalSoundPlayer::Finalize(SoundActor* actor) {
    for (SoundList::iterator it = sounds.begin(); it != sounds.end();) {
        SoundList::iterator current = it++; if (current->soundActor == actor) { BasicSound& sound = *current; sound.DetachSoundActor(actor); sounds.erase(current); sound.DetachExternalSoundPlayer(this); }
    }
}
// 0x10eb020 _ZN2nn3atk6detail19ExternalSoundPlayer11RemoveSoundEPNS1_10BasicSoundE
void ExternalSoundPlayer::RemoveSound(BasicSound* sound) { sounds.erase(sounds.iterator_to(*sound)); sound->DetachExternalSoundPlayer(this); }
inline BasicSound* ExternalSoundPlayer::GetLowestPrioritySound() {
    int lowest = 128; BasicSound* sound = nullptr;
    for (SoundList::iterator it = sounds.begin(); it != sounds.end(); ++it) { const int priority = it->GetPlayerPriority(); if (lowest > priority) { sound = &*it; lowest = priority; } }
    return sound;
}
// 0x10eb060 _ZN2nn3atk6detail19ExternalSoundPlayer11AppendSoundEPNS1_10BasicSoundE
bool ExternalSoundPlayer::AppendSound(BasicSound* sound) {
    const int priority = sound->GetPlayerPriority(); if (playableCount == 0) { return false; }
    while (GetPlayingSoundCount() >= playableCount) { BasicSound* drop = GetLowestPrioritySound(); if (drop == nullptr) { return false; } if (priority < drop->GetPlayerPriority()) { return false; } drop->Finalize(); }
    sounds.push_back(*sound); sound->AttachExternalSoundPlayer(this); return true;
}
// 0x10eb1c0 _ZN2nn3atk6detail19ExternalSoundPlayer21SetPlayableSoundCountEi
void ExternalSoundPlayer::SetPlayableSoundCount(int count) { playableCount = count; while (GetPlayingSoundCount() > playableCount) { GetLowestPrioritySound()->Finalize(); } }
// 0x10eb2a0 _ZN2nn3atk6detail19ExternalSoundPlayer12CanPlaySoundEi
bool ExternalSoundPlayer::CanPlaySound(int priority) {
    if (playableCount == 0) { return false; }
    if (GetPlayingSoundCount() >= playableCount) { BasicSound* drop = GetLowestPrioritySound(); if (drop == nullptr) { return false; } if (priority < drop->GetPlayerPriority()) { return false; } }
    return true;
}
// 0x10ebde0 _ZN2nn3atk6detail10PlayerHeapC2Ev
PlayerHeap::PlayerHeap() : player(nullptr), begin(nullptr), end(nullptr), used(nullptr), state(State_None) {}
// 0x10ebe10 _ZN2nn3atk6detail10PlayerHeapD2Ev
// 0x10ebe50 _ZN2nn3atk6detail10PlayerHeapD0Ev
PlayerHeap::~PlayerHeap() { Clear(); used = nullptr; state = State_None; }
void PrepareMemory(void* buffer, size_t size);                             // 0x110b1d0
// 0x10ebe90 _ZN2nn3atk6detail10PlayerHeap6CreateEPvm
bool PlayerHeap::Create(void* buffer, size_t size) {
    PrepareMemory(buffer, size); char* top = static_cast<char*>(buffer) + size; char* aligned = reinterpret_cast<char*>(util::AlignUp(reinterpret_cast<u64>(buffer), 4096)); if (aligned > top) { return false; }
    begin = aligned; end = top; used = aligned; return true;
}
// 0x10ebfe0 _ZN2nn3atk6detail10PlayerHeap8AllocateEm
void* PlayerHeap::Allocate(size_t size) { char* p = used; char* next = p + size; if (next > end) { return nullptr; } used = reinterpret_cast<char*>(util::AlignUp(reinterpret_cast<u64>(next), 4096)); return p; }
// 0x10ec010 _ZN2nn3atk6detail10PlayerHeap8AllocateEmPFvPvES3_
void* PlayerHeap::Allocate(size_t size, void (*callback)(void*), void* argument) {
    char* p = used; char* tail = p + size; char* next = tail + sizeof(Section); if (next > end) { return nullptr; } used = reinterpret_cast<char*>(util::AlignUp(reinterpret_cast<u64>(next), 4096));
    Section* section = new (tail) Section(); section->callback = callback; section->argument = argument; sections.push_back(*section); return p;
}
// 0x10ec060 _ZN2nn3atk6detail10PlayerHeap19GetAllocatedAddressEPKv
const void* PlayerHeap::GetAllocatedAddress(const void* p) { return p; }
} } }
