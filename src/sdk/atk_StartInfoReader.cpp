// nn::atk::detail::StartInfoReader: what a sound starts with. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchivePlayer.h"
namespace nn { namespace atk { namespace detail {
// 0x10eff20 _ZN2nn3atk6detail15StartInfoReaderC2ERKNS0_12SoundArchive9SoundInfoE
StartInfoReader::StartInfoReader(const SoundArchive::SoundInfo& info)
    : startOffsetType(0), startOffset(0), delayTime(0), delayCount(0), updateType(0), playerPriority(info.playerPriority), playerId(info.playerId), actorPlayerId(info.actorPlayerId), sequenceSoundInfo(nullptr), streamSoundInfo(nullptr), streamSoundMetaInfo(nullptr), streamSoundMetaInfo2(nullptr), waveSoundInfo(nullptr), loopInfo(nullptr), subMixIndex(0), outputReceiver(nullptr), isFlag(true) {}
// 0x10eff60 _ZN2nn3atk6detail15StartInfoReader4ReadEPKNS0_14SoundStartable9StartInfoE
void StartInfoReader::Read(const SoundStartable::StartInfo* info) {
    if (info == nullptr) { return; }
    if (info->enableFlag & 1 << 0) { startOffsetType = info->startOffsetType; startOffset = info->startOffset; }
    if (info->enableFlag & 1 << 2) { playerPriority = info->playerPriority; }
    if (info->enableFlag & 1 << 1) { playerId = info->playerId; }
    if (info->enableFlag & 1 << 3) { actorPlayerId = info->actorPlayerId; }
    if (info->enableFlag & 1 << 4) { sequenceSoundInfo = &info->sequenceSoundInfo; }
    if (info->enableFlag & 1 << 5) { streamSoundInfo = &info->streamSoundInfo; }
    if (info->enableFlag & 1 << 10) { streamSoundMetaInfo = &info->streamSoundMetaInfo; }
    if (info->enableFlag & 1 << 11) { streamSoundMetaInfo2 = &info->streamSoundMetaInfo2; }
    if (info->enableFlag & 1 << 6) { waveSoundInfo = &info->waveSoundInfo; }
    if (info->enableFlag & 1 << 12) { delayTime = info->delayTime; }
    if (info->enableFlag & 1 << 13 && !(info->enableFlag & 1 << 12)) { delayCount = info->delayCount; }
    if (info->enableFlag & 1 << 14) { updateType = info->updateType; }
    if (info->enableFlag & 1 << 15) { subMixIndex = info->subMixIndex; }
    if (info->enableFlag & 1 << 16) { outputReceiver = info->outputReceiver; }
    if (info->enableFlag & 1 << 17) { loopInfo = &info->loopInfo; }
    if (info->enableFlag & 1 << 18) { isFlag = info->isFlag; }
}
} } }
