// nn::atk::detail::driver::StreamSoundRegion: the part of a stream that is played, and the way to the next one. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundLoader.h"
namespace nn { namespace atk { namespace detail { namespace driver {
namespace {
inline void SetContext(AdpcmContext* p, const AdpcmContext& q) { p->scale = q.scale; p->history[0] = q.history[0]; p->history[1] = q.history[1]; }
inline int Strncmp(const char* a, const char* b, int count) { for (; count > 0; count--, a++, b++) { const unsigned char x = *a; const unsigned char y = *b; if (x == 0 || x != y) { return x - y; } } return 0; }
inline int FindRegion(StreamSoundFile::RegionInfo* region, const char* name, const IRegionInfoReadable& reader, const int& count) { for (int i = 0; i < count; i++) { reader.ReadRegionInfo(region, i); if (Strncmp(region->name, name, 64) == 0) { return i; } } return -1; }
}
// 0x11020c0 _ZN2nn3atk6detail6driver17StreamSoundRegion10InitializeEv
void StreamSoundRegion::Initialize() { isCallbackUsed = false; isRegionIndexCheckEnabled = false; isStarted = false; callback = nullptr; argument = nullptr; contextPosition = 0xffffffff; }
// 0x11020e0 _ZN2nn3atk6detail6driver17StreamSoundRegion8TryStartERKNS1_19IRegionInfoReadableERKNS2_20StreamDataInfoDetailE
bool StreamSoundRegion::TryStart(const IRegionInfoReadable& reader, const StreamDataInfoDetail& info) {
    if (isStarted) { return true; } regionNo = 0; name = nullptr; isNameEnabled = false;
    StreamSoundFile::RegionInfo region; isCallbackUsed = reader.ReadRegionInfo(&region, 0); isRegionIndexCheckEnabled = info.isRegionIndexCheckEnabled;
    if (isCallbackUsed && callback != nullptr) { if (!ChangeRegion(0, reader, info)) { return false; } } else { begin = 0; end = info.sampleCount; }
    position = begin; isStarted = true; return true;
}
// OPEN 0x11021b0 _ZN2nn3atk6detail6driver17StreamSoundRegion12ChangeRegionEiRKNS1_19IRegionInfoReadableERKNS2_20StreamDataInfoDetailE: the compare of the two names in the loop is turned the other way
bool StreamSoundRegion::ChangeRegion(int current, const IRegionInfoReadable& reader, const StreamDataInfoDetail& info) {
    StreamRegionCallbackParam param; param.regionNo = current; param.regionCount = info.regionCount; param.reader = &reader; if (name != nullptr) { util::Strlcpy(param.regionName, name, sizeof(param.regionName)); } else { memset(param.regionName, 0, sizeof(param.regionName)); } param.isRegionNameEnabled = isNameEnabled;
    if (callback(&param, argument) == 0) { return false; }
    StreamSoundFile::RegionInfo region; int found; if (param.isRegionNameEnabled && (found = FindRegion(&region, param.regionName, reader, info.regionCount)) != -1) { regionNo = found; util::Strlcpy(nameBuffer, param.regionName, sizeof(nameBuffer)); name = nameBuffer; isNameEnabled = param.isRegionNameEnabled; }
    else { regionNo = param.regionNo; name = nullptr; isNameEnabled = false; }
    if (reader.ReadRegionInfo(&region, regionNo)) {
        begin = region.startFrame; end = region.endFrame; if (isRegionIndexCheckEnabled) { isEnabled = region.isEnabled; } else { isEnabled = true; }
        if (info.format == SampleFormat_DspAdpcm) { for (int i = 0; i < info.channelCount; i++) { SetContext(&contexts[i].context, region.adpcmContext[i]); } contextPosition = begin; }
    } else { begin = 0; end = info.sampleCount; isEnabled = true; }
    return true;
}
// 0x11024f0 _ZN2nn3atk6detail6driver17StreamSoundRegion17TryMoveNextRegionERKNS1_19IRegionInfoReadableERKNS2_20StreamDataInfoDetailE
bool StreamSoundRegion::TryMoveNextRegion(const IRegionInfoReadable& reader, const StreamDataInfoDetail& info) {
    if (info.isLoop) { begin = info.loopStart; end = info.sampleCount; position = begin; return true; }
    if (isCallbackUsed && callback != nullptr) { if (ChangeRegion(regionNo, reader, info)) { position = begin; return true; } }
    position = end; return false;
}
// 0x1102590 _ZN2nn3atk6detail6driver17StreamSoundRegion11SetPositionEl
void StreamSoundRegion::SetPosition(s64 value) { position = value; }
// 0x11025a0 _ZN2nn3atk6detail6driver17StreamSoundRegion11AddPositionEl
void StreamSoundRegion::AddPosition(s64 value) { position += value; }
// 0x11025b0 _ZNK2nn3atk6detail6driver17StreamSoundRegion13IsFirstRegionEv
bool StreamSoundRegion::IsFirstRegion() const { return regionNo == 0; }
} } } }
