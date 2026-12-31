// Plays a timeline, on its own or in time with a sound.
#include "event/TimelinePlayer.h"
#include "game/AudioSystem.h"
#include "game/LoadManager.h"
#include "game/World.h"
#include "util/SharedCast.h"

namespace event {

int gForbidLaunchAppletCount;  // 0x1cb22c0

// 0x08009a0 _ZN5event18forbidLaunchAppletEv
void forbidLaunchApplet() {
    if (gForbidLaunchAppletCount <= 0) {
        std::shared_ptr<AppletControl> applet = World::instance().mAppletControl;
        if (applet) applet->mFlags &= ~AppletControl::cAllowed;
        gForbidLaunchAppletCount = 1;
    } else {
        gForbidLaunchAppletCount++;
    }
}

// 0x0800ac0 _ZN5event20unforbidLaunchAppletEv
void unforbidLaunchApplet() {
    if (gForbidLaunchAppletCount > 0) {
        std::shared_ptr<AppletControl> applet = World::instance().mAppletControl;
        if (applet) applet->mFlags |= AppletControl::cAllowed;
        gForbidLaunchAppletCount = 0;
    } else {
        gForbidLaunchAppletCount = 0;
    }
}

static inline void releaseLaunchApplet() {
    if (gForbidLaunchAppletCount > 0) {
        if (gForbidLaunchAppletCount == 1) unforbidLaunchApplet();
        else gForbidLaunchAppletCount--;
    }
}

static inline std::shared_ptr<TimelineFile> waitForFile(FileLoading* loading) {
    loading->wait();
    return castTo<TimelineFile>(loading->mResult);
}

// 0x003d9f0 _ZNK5event14TimelineHandle4fileEv
std::shared_ptr<TimelineFile> TimelineHandle::file() const {
    FileLoading* loading = reinterpret_cast<FileLoading*>(mLoading.get());
    if (!loading) return castTo<TimelineFile>(reinterpret_cast<const std::shared_ptr<Type_1cab4d0>&>(mResource));
    return waitForFile(loading);
}

// 0x10a1080 _ZN5event17TimelinePlayerPtrC2Ev
TimelinePlayerPtr::TimelinePlayerPtr() noexcept { mPlayer = TimelinePlayer::make(); }

// 0x10a5340 _ZN5event11runTimelineEPNS_14TimelinePlayerER11TaskManagerRK11TaskOptions
std::shared_ptr<TimelineTask> runTimeline(TimelinePlayer* player, TaskManager& tasks, const TaskOptions& options) {
    std::shared_ptr<TimelineTask> task = startTimeline(player);
    tasks.add(task, false, options);
    return task;
}

// 0x10a1be0 _ZN5event14TimelinePlayer11setTimelineERKNS_11TimelineRefE
void TimelinePlayer::setTimeline(const TimelineRef& timeline) { bind(timeline); }

// The object that loads and runs the current scene, as far as the timelines need it.
struct TimelineOwner {
    char _00[0x50];
    TimelineSystem mTimelines;  // 0x50
};
struct SceneTask {
    char _00[0x60];
    std::shared_ptr<TimelineOwner> mOwner;  // 0x60
};
static inline std::shared_ptr<TimelineOwner> currentOwner() {
    const LoadManager& manager = LoadManager::instance();
    if (manager.mTasks.empty()) return nullptr;
    return reinterpret_cast<const SceneTask*>(manager.mTasks.front().get())->mOwner;
}

// The same as World::instance(), under a type of its own. The game's counts for the release of the old World differ here from those
// that all other users need, and one template function can only have one row. A stand-in: what differs in the game is not known.
struct TimelineWorld : World {};
static inline World& worldForTimeline() {
    using Holder = std::unique_ptr<TimelineWorld, void (*)(TimelineWorld*)>;
    Holder& holder = reinterpret_cast<Holder&>(World::sInstance);
    if (!holder)
        holder = Holder(static_cast<TimelineWorld*>(new World), reinterpret_cast<void (*)(TimelineWorld*)>(&World::destroy));
    return *holder;
}

// 0x0802420 _ZN5event12playTimelineERKNS_14TimelineHandleERKN3ore10StringViewEff
// 0x0803340 _ZNK5event13TimelineRange5frontEv
// 0x0803130 _ZNK5event13TimelineRange4sizeEv
// 0x0803cb0 _ZNKSt3__18functionIFN5event11TimelineRefElEEclEl
// 0x0803b00 _ZZN5event12playTimelineERKNS_14TimelineHandleERKN3ore10StringViewEffENK3$_0clEv
// 0x0803880 _ZZN5event12playTimelineERKNS_14TimelineHandleERKN3ore10StringViewEffENK3$_1clEv
// 0x08034b0 _ZZN5event12playTimelineERKNS_14TimelineHandleERKN3ore10StringViewEffENK3$_4clEv
std::shared_ptr<ActionTask> playTimeline(const TimelineHandle& timeline, const ore::StringView& sound, float rate, float volume) {
    TaskManager& tasks = worldForTimeline().mTasks;
    std::shared_ptr<ActionTask> result;
    bool hasSound = false;
    std::shared_ptr<TimelineFile> file = timeline.file();
    if (!file) return nullptr;
    if (listTimelines(file->mData).size() != 1) return nullptr;
    TimelineRef clip = listTimelines(file->mData).front();
    if (!clip.mFile || !clip.mClip) return nullptr;
    TimelinePlayerPtr player;
    player.setTimeline(clip);
    TimelineSystem& system = currentOwner()->mTimelines;
    system.attach(player.get());
    if (!sound.empty()) {
        forbidLaunchApplet();
        AudioSystem::instance().playJingle(sound, false, 0, 0, volume);
        player->setClock([player, sound] {
            if (AudioSystem::instance().isWaiting(sound)) {
                long position = AudioSystem::instance().samplePosition(sound);
                int rate = AudioSystem::instance().sampleRate(sound);
                float seconds = float(position) / float(rate);
                return player->mFramesPerSecond * seconds;
            }
            float step = gSecondsPerFrame * player->mFramesPerSecond * player->mRate;
            return step + (player->mClip ? player->mTime : 0.0f);
        });
        auto isStarted = tasks.wait(
            [sound] { return AudioSystem::instance().isWaiting(sound) && AudioSystem::instance().sampleRate(sound) > 0; }, [] {}, false,
            TaskOptions());
        result = runAfter(isStarted, [player, &tasks] { return runTimeline(player.get(), tasks, TaskOptions()); });
        hasSound = true;
    } else {
        player->setRate(rate);
        result = runTimeline(player.get(), tasks, TaskOptions());
    }
    whenEnded(result, [player, hasSound] {
        if (hasSound) releaseLaunchApplet();
        {
            const std::function<float()>& none = nullptr;
            player->setClock(none);
        }
        player->stop();
    });
    return result;
}

}  // namespace event
