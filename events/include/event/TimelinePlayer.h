#pragma once
#include <algorithm>
#include <functional>
#include <iterator>
#include <memory>
#include "event/Timeline.h"
#include "util/TypeInfo.h"

// Placeholder names: how a timeline (a .bevfl file with clips and triggers on a time line) is played.
namespace event {

struct TimelineData;  // the parsed file
struct TimelineClip;

// A timeline inside its file.
struct TimelineRef {
    std::shared_ptr<TimelineData> mFile;  // 0x00
    const TimelineClip* mClip;            // 0x10
};
// The same for reading only.
struct ConstTimelineRef {
    ConstTimelineRef(const TimelineRef& other) : mFile(other.mFile), mClip(other.mClip) {}
    std::shared_ptr<const TimelineData> mFile;  // 0x00
    const TimelineClip* mClip;                  // 0x10
};

// All timelines of a file. The iterators make the entries from their number with a function.
class TimelineRange {
public:
    class Iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = TimelineRef;
        using difference_type = ptrdiff_t;
        using pointer = const TimelineRef*;
        using reference = TimelineRef;

        difference_type operator-(const Iterator& other) const { return mIndex - other.mIndex; }
        TimelineRef operator*() const { return mGet(mIndex); }

    private:
        ptrdiff_t mIndex;                           // 0x00
        std::function<TimelineRef(ptrdiff_t)> mGet;  // 0x10
    };

    Iterator begin() const { return mBegin; }
    Iterator end() const { return mEnd; }
    size_t size() const { return std::distance(begin(), end()); }  // 0x0803130
    TimelineRef front() const noexcept { return *mBegin; }                  // 0x0803340

private:
    Iterator mBegin;  // 0x00
    Iterator mEnd;    // 0x40
};
TimelineRange listTimelines(const TimelineData* data);  // 0x10a8950

class TimelineTask : public SkippableUpdateTask {};

// Plays one timeline.
class TimelinePlayer {
public:
    static std::shared_ptr<TimelinePlayer> make();    // 0x10a10e0
    void setTimeline(const TimelineRef& timeline);    // 0x10a1be0
    void bind(ConstTimelineRef timeline);             // 0x10a1cc0
    void setRate(float rate) { mRate = std::max(rate, 0.0f); }
    float time() const { return mClip ? mTime : 0.0f; }
    void stop();                                      // 0x10a1ee0
    // What gives the time instead of the frames.
    void setClock(const std::function<float()>& clock) { mClock = clock; }

    char _000[0x60];
    const TimelineClip* mClip;  // 0x060
    char _068[0x28];
    float mTime;                // 0x090
    char _094[0xcc];
    float mFramesPerSecond;     // 0x160
    float mRate;                // 0x164
    char _168[8];
    std::function<float()> mClock;  // 0x170
};
// Makes a player and owns it.
class TimelinePlayerPtr {
public:
    TimelinePlayerPtr() noexcept;  // 0x10a1080
    TimelinePlayer* get() const { return mPlayer.get(); }
    void setTimeline(TimelineRef timeline) { mPlayer->setTimeline(timeline); }
    TimelinePlayer* operator->() const { return mPlayer.get(); }

private:
    std::shared_ptr<TimelinePlayer> mPlayer;
};
std::shared_ptr<TimelineTask> startTimeline(TimelinePlayer* player);  // 0x10a5480
std::shared_ptr<TimelineTask> runTimeline(TimelinePlayer* player, TaskManager& tasks, const TaskOptions& options);  // 0x10a5340

// The actors and actions the timelines of a scene can use.
class TimelineSystem {
public:
    void attach(TimelinePlayer* player);  // 0x1089e60
};

// What a file of the game becomes when it is loaded.
struct Type_1cab4d0 {
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    TYPE_INFO_ROOT(Type_1cab4d0);
};
class TimelineFile : public Type_1cab4d0 {  // Type_1cab4c0
public:
    TYPE_INFO(TimelineFile, Type_1cab4d0);

    char _08[0x58];
    TimelineData* mData;  // 0x60
};

// A file that is still being loaded.
class FileLoading {
public:
    void wait();  // 0x003dc20

    char _00[0x38];
    std::shared_ptr<Type_1cab4d0> mResult;  // 0x38
};

}  // namespace event
