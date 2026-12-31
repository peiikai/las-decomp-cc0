// nn::atk::detail::driver::MmlSequenceTrackAllocator: the tracks of all sequence sounds in one pool. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x10f9370 _ZN2nn3atk6detail6driver25MmlSequenceTrackAllocator10AllocTrackEPNS2_19SequenceSoundPlayerE
SequenceTrack* MmlSequenceTrackAllocator::AllocTrack(SequenceSoundPlayer* player) {
    MmlSequenceTrack* track = pool.Alloc(); if (track != nullptr) { track->SetPlayer(player); track->SetParser(parser); }
    return track;
}
// 0x10f93c0 _ZN2nn3atk6detail6driver25MmlSequenceTrackAllocator9FreeTrackEPNS2_13SequenceTrackE
void MmlSequenceTrackAllocator::FreeTrack(SequenceTrack* track) { track->SetPlayer(nullptr); pool.Free(static_cast<MmlSequenceTrack*>(track)); }
// 0x10f9410 _ZN2nn3atk6detail6driver25MmlSequenceTrackAllocator6CreateEPvm
int MmlSequenceTrackAllocator::Create(void* buffer, size_t size) { return pool.Create(buffer, size); }
// 0x10f9420 _ZN2nn3atk6detail6driver25MmlSequenceTrackAllocator7DestroyEv
void MmlSequenceTrackAllocator::Destroy() { pool.Destroy(); }
// 0x10f9430 _ZN2nn3atk6detail6driver22SequenceTrackAllocatorD2Ev
// 0x10f9440 _ZN2nn3atk6detail6driver25MmlSequenceTrackAllocatorD0Ev
// 0x10f9450 _ZNK2nn3atk6detail6driver25MmlSequenceTrackAllocator24GetAllocatableTrackCountEv
int MmlSequenceTrackAllocator::GetAllocatableTrackCount() const { return pool.Count(); }
} } } }
