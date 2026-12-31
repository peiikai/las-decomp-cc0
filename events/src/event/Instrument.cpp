// The melody of a musical instrument, played when the player gets it.
#include "event/EventArgs.h"
#include "event/Handlers.h"
#include "game/AudioSystem.h"
#include "game/ItemData.h"
#include "game/World.h"

namespace event {
namespace audio {

// 0x0807f20 _ZN5event5audio28PlayAndWaitMusicalInstrumentERKNS_9ActionArgE
// 0x0808bb0 _ZZN5event5audio28PlayAndWaitMusicalInstrumentERKNS_9ActionArgEENK3$_0clEv
// 0x0808920 _ZZN5event5audio28PlayAndWaitMusicalInstrumentERKNS_9ActionArgEENK3$_1clEv
// 0x0808590 _ZNSt3__18functionIFbvEEC2IZN5event5audio28PlayAndWaitMusicalInstrumentERKNS4_9ActionArgEE3$_0vEET_
// 0x0808670 _ZNSt3__18functionIFvvEEC2IZN5event5audio28PlayAndWaitMusicalInstrumentERKNS4_9ActionArgEE3$_1vEET_
// 0x0808750 _ZNSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEED0Ev
// 0x0808760 _ZNKSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEE7__cloneEv
// 0x0808830 _ZNKSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEE7__cloneEPNS0_6__baseISA_EE
// 0x0808910 _ZNSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_1NS_9allocatorIS7_EEFvvEEclEv
// 0x08089f0 _ZNKSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEE7__cloneEv
// 0x0808ac0 _ZNKSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEE7__cloneEPNS0_6__baseISA_EE
// 0x0808b80 _ZNSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEED0Ev
// 0x0808ba0 _ZNSt3__110__function6__funcIZN5event5audio28PlayAndWaitMusicalInstrumentERKNS2_9ActionArgEE3$_0NS_9allocatorIS7_EEFbvEEclEv
ActionResult PlayAndWaitMusicalInstrument(const ActionArg& arg) {
    TaskManager& tasks = World::instance().mTasks;
    ore::StringView key = arg.params().getString("itemKey");
    std::shared_ptr<const ItemRow> row = ItemData::instance().mItems->find(key);
    int itemId = row->mItemId;
    static const FixedString<32> cLabels[] = {
        "BGM_INST_VIOLIN",  "BGM_INST_HORN",     "BGM_INST_BELL",  "BGM_INST_HARP",
        "BGM_INST_MARIMBA", "BGM_INST_TRIANGLE", "BGM_INST_ORGAN", "BGM_INST_DRUM",
    };
    const FixedString<32>& label = cLabels[itemId - 0x32];
    AudioSystem::instance().playJingle(label, false, 0, 0, 1.0f);
    return tasks.wait(
        [label] {
            bool isPlaying = AudioSystem::instance().isPlaying(label);
            bool isWaiting = AudioSystem::instance().isWaiting(label);
            bool isStarting = AudioSystem::instance().isStarting(label);
            return !(isPlaying || isWaiting || isStarting);
        },
        [label] { AudioSystem::instance().mMusic.stop(label, 0); }, false, TaskOptions());
}

}  // namespace audio
}  // namespace event
