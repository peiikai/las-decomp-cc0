// The message after an instrument was found.
#include "event/FlowTask.h"
#include "event/Handlers.h"
#include "game/AssetManager.h"
#include "game/GameState.h"
#include "game/World.h"

namespace event {

namespace dialog {

static const int cInstrumentCount = 8;

// Bits 7 to 14 of the second word of items.
static const int cFirstInstrument = 7;

static bool hasItem(uint8_t bit) { return gGameData.mSave->mItems[1] & (1ull << bit); }

// 0x080d000 _ZNK5event9FlowRange5frontEv
// 0x08d0890 _ZN5event6dialog16countInstrumentsEv
uint8_t countInstruments() {
    uint8_t count = 0;
    for (int i = 0; i < cInstrumentCount; ++i) count += hasItem(cFirstInstrument + i);
    return count;
}

// Not constexpr, as the game fills the list when it is first used.
static inline ore::StringView entryPoint(const char* name) { return name; }

// 0x08d0180 _ZN5event6dialog21ShowInstrumentMessageEh
ActionResult ShowInstrumentMessage(uint8_t dungeon) {
    static const ore::StringView sEntryPoints[] = {
        entryPoint("Uncompleted_Ann"),
        entryPoint("FullMoonCello_Ann"),
        entryPoint("ConchHorn_Ann"),
        entryPoint("SeaLilysBell_Ann"),
        entryPoint("SurfHarp_Ann"),
        entryPoint("WindMarimba_Ann"),
        entryPoint("CoralTriangle_Ann"),
        entryPoint("EveningCalmOrgan_Ann"),
        entryPoint("ThunderDrum_Ann"),
    };
    if (dungeon >= cInstrumentCount) return nullptr;
    size_t index = 0;
    if (countInstruments() >= cInstrumentCount) {
        index = cInstrumentCount;
    } else if (dungeon < cInstrumentCount - 1) {
        uint8_t next = dungeon + 1;
        if (!hasItem(cFirstInstrument + 1 + dungeon)) index = next;
    }
    TimelineHandle handle = AssetManager::instance().load("event/MusicalInstrument.bfevfl");
    std::shared_ptr<TimelineFile> file = handle.file();
    FlowRef flow = listFlows(file->mData).front();
    std::shared_ptr<FlowRun> run = prepareFlow(flow, sEntryPoints[index]);
    FlowRun* flowRun = run.get();
    if (!flowRun) return nullptr;
    evfl::ActorBindings bindings;
    evfl::addActor(&bindings, "Dialog");
    registerDialog(&bindings, "Dialog");
    connectActors(&bindings, run);
    return runFlow(flowRun, World::instance().mTasks, nullptr);
}

}  // namespace dialog

}  // namespace event
