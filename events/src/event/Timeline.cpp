// The part of the "GameControl" event system that plays timelines.
#include "event/Timeline.h"
#include "event/Handlers.h"
#include "game/AssetManager.h"
#include "game/LoadManager.h"
#include "game/World.h"

namespace event {

// 0x0800d80 _ZN5event15PreloadTimelineERKNS_9ActionArgE
ActionResult PreloadTimeline(const ActionArg& arg) {
    ore::StringView filename = arg.params().getString("filename");
    TimelineHandle timeline = loadTimeline(filename);
    return waitFor(timeline.work(), [] {});
}

// 0x0801120 _ZN5event7waitForERKNSt3__110shared_ptrINS_8LoadTaskEEERKNS0_8functionIFvvEEE
std::shared_ptr<SkippableLoadTask> waitFor(const std::shared_ptr<LoadTask>& work, const std::function<void()>& onSkip) {
    auto task = std::make_shared<WaitLoadTask>(work, onSkip);
    return task;
}

// 0x08011c0 _ZNSt3__110shared_ptrIN5event12WaitLoadTaskEE11make_sharedIJRKNS0_INS1_8LoadTaskEEERKNS_8functionIFvvEEEEEES3_DpOT_
// 0x08012b0 _ZN5event12WaitLoadTaskC1ERKNSt3__110shared_ptrINS_8LoadTaskEEERKNS1_8functionIFvvEEE
// 0x08013e0 _ZN5event12WaitLoadTask5endedEv
// 0x0801410 _ZN5event12WaitLoadTask6isDoneEv
// 0x0801430 _ZN5event12WaitLoadTask6resultEv
// 0x0801440 _ZN5event12WaitLoadTask4skipEv
// 0x08014d0 _ZN5event12WaitLoadTask9isSkippedEv
// 0x08013a0 _ZN5event12WaitLoadTaskD1Ev
// 0x08013b0 _ZN5event12WaitLoadTaskD0Ev
// 0x08014e0 _ZTv0_n24_N5event12WaitLoadTaskD1Ev
// 0x08014f0 _ZTv0_n24_N5event12WaitLoadTaskD0Ev
// 0x0801550 _ZN5event12WaitLoadTaskD2Ev
// 0x08015f0 _ZNSt3__120__shared_ptr_emplaceIN5event12WaitLoadTaskENS_9allocatorIS2_EEED2Ev
// 0x0801620 _ZNSt3__120__shared_ptr_emplaceIN5event12WaitLoadTaskENS_9allocatorIS2_EEED0Ev

// 0x0801700 _ZN5event14InvokeTimelineERKNS_9ActionArgE
ActionResult InvokeTimeline(const ActionArg& arg) {
    ore::StringView filename = arg.params().getString("filename");
    float rate = arg.params().getFloat("rate");
    TimelineHandle timeline = loadTimeline(filename);
    auto loaded = waitFor(timeline.work(), [] {});
    return runAfter(loaded, [timeline, rate] { return playTimeline(timeline, ore::StringView(), rate, 1.0f); });
}

// 0x0801060 _ZN5event12loadTimelineERKN3ore10StringViewE
TimelineHandle loadTimeline(const ore::StringView& filename) {
    FixedString<0x104> path;
    formatString(path, "event/tl/{0}.bfevfl", filename);
    return AssetManager::instance().load(path);
}

// 0x0803e10 _ZN5event24InvokeStreamSyncTimelineERKNS_9ActionArgE
ActionResult InvokeStreamSyncTimeline(const ActionArg& arg) {
    ore::StringView filename = arg.params().getString("filename");
    ore::StringView label = arg.params().getString("label");
    float volume = arg.params().getFloat("volume");
    TimelineHandle timeline = loadTimeline(filename);
    auto loaded = waitFor(timeline.work(), [] {});
    return runAfter(loaded, [timeline, label, volume] { return playTimeline(timeline, label, 1.0f, volume); });
}

// 0x07ffc50 _ZN5event8LoadZoneERKNS_9ActionArgE
ActionResult LoadZone(const ActionArg& arg) {
    int zone = arg.params().getInt("zoneID");
    std::shared_ptr<Level> level = World::instance().mScene->findLevel();
    if (!level) return nullptr;
    std::shared_ptr<Waitable> loading = level->loadZone(zone);
    if (!loading) return nullptr;
    whenEnded(loading, [zone] {
        std::shared_ptr<Level> level = World::instance().mScene->findLevel();
        if (level) setZoneVisible(level->mZoneObjects.begin(), level->mZoneObjects.end(), zone, true);
    });
    whenEnded(LoadManager::instance().current(), [zone] {
        std::shared_ptr<Level> level = World::instance().mScene->findLevel();
        if (level) level->mZoneMemory.keep(zone);
    });
    return waitFor(loading, [] {});
}

}  // namespace event
