// nn::atk::detail::driver::MmlSequenceTrack: a track that reads its commands with an MmlParser. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x10f9460 _ZN2nn3atk6detail6driver16MmlSequenceTrackC2Ev
MmlSequenceTrack::MmlSequenceTrack() {}
// 0x10f9490 _ZN2nn3atk6detail6driver16MmlSequenceTrack5ParseEb
SequenceTrack::ParseResult MmlSequenceTrack::Parse(bool isNoteOnEnabled) { return parser->Parse(this, isNoteOnEnabled); }
// 0x10f94b0 _ZN2nn3atk6detail6driver16MmlSequenceTrackD0Ev
} } } }
