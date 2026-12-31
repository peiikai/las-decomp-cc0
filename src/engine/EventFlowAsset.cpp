// build: lto
// Event flow files (.bfevfl) as assets: the timelines of one. Names are ours.
#include "engine/AssetCast.h"
#include <functional>
#include "engine/MessageFile.h"

#define USED __attribute__((used))

namespace engine {
struct EventTimelineData {
    uint32_t mMagic;                    // "TLIN"
};
// Places in the file that are pointers in memory. A section can stand somewhere else than the rest of the file.
struct RelocationSection {              // size 0x18
    char* mData;
    int mOffset, mSize;
    int mFirst, mCount;                 // its entries
};
struct RelocationEntry {                // up to 32 places one after the other
    int mOffset;
    uint32_t mMask;
};
struct RelocationTable {                // "RELT"
    void relocate() {
        char* file = reinterpret_cast<char*>(this) - mOffset;
        const int count = mCount;
        const RelocationEntry* entries = reinterpret_cast<const RelocationEntry*>(&mSections[count]);
        for (int i = 0; i < count; ++i) {
            const RelocationSection& section = mSections[i];
            char* base = section.mData ? section.mData - section.mOffset : file;
            const int last = section.mFirst + section.mCount;
            for (int k = section.mFirst; k < last; ++k) {
                uint32_t mask = entries[k].mMask;
                uint64_t* place = reinterpret_cast<uint64_t*>(file + entries[k].mOffset);
                for (int bit = 0; bit < 32; ++bit, ++place) {
                    if (mask & (1u << bit)) {
                        char*& to = reinterpret_cast<char*&>(*place);
                        const int offset = int(reinterpret_cast<intptr_t>(to));
                        to = offset ? base + offset : nullptr;
                    }
                }
            }
        }
    }
    uint32_t mMagic;
    int mOffset;                        // from the start of the file
    int mCount;
    int _c;
    RelocationSection mSections[1];     // the entries follow
};
struct EventNames {                     // "DIC "
    int mMagic;
    int mCount;
};
struct EventFlowData {                  // "BFEVFL"
    RelocationTable* getRelocations() { return mRelocations ? reinterpret_cast<RelocationTable*>(reinterpret_cast<char*>(this) + mRelocations) : nullptr; }
    void relocate() {
        if (mFlags & 1) return;
        getRelocations()->relocate();
        mFlags |= 1;
    }
    int getTimelineCount() const { return mTimelineNames->mCount; }
    char _0[0x14];
    uint16_t mFlags;                    // +0x14: 1 when the pointers are ready
    int mRelocations;                   // +0x18
    char _1c[0x1c];
    const EventTimelineData* const* mTimelines;     // +0x38
    const EventNames* mTimelineNames;               // +0x40
};
class EventFlowAsset;
struct EventFlow {                      // size 0x30
    EventFlow(EventFlowAsset* asset, const SharedText& text) : mFile(asset), mText(text), mData(nullptr) {
        EventFlowData* data = reinterpret_cast<EventFlowData*>(const_cast<char*>(mText.mText.mText));
        data->relocate();
        mData = data;
    }
    EventFlowAsset* mFile;
    SharedText mText;                   // +0x08: the whole file
    EventFlowData* mData;               // +0x28
};
class EventFlowAsset : public AssetBase {
public:
    explicit EventFlowAsset(const MessageFileData& data);
    virtual ~EventFlowAsset();
    virtual bool isKind(const AssetType& type) const;
    virtual const AssetType& getType() const;
    virtual const AssetId& getLoaderId() const;
    const std::weak_ptr<ReadyState>& getWeak() const { return *reinterpret_cast<const std::weak_ptr<ReadyState>*>(reinterpret_cast<const char*>(this) + 8); }
    std::shared_ptr<ReadyState> getSelf() const { return std::shared_ptr<ReadyState>(getWeak()); }
    std::unique_ptr<EventFlow> mFlow;   // +0x60
};
EventFlowAsset::EventFlowAsset(const MessageFileData& data) : AssetBase(data) { mFlow.reset(new EventFlow(this, data.mData)); }
EventFlowAsset::~EventFlowAsset() {}
struct EventFlowLoader {
    std::shared_ptr<AssetBase> make(const MessageFileData& data) const;
};
// 0x10a9010 _ZNK6engine15EventFlowLoader4makeERKNS_15MessageFileDataE
USED std::shared_ptr<AssetBase> EventFlowLoader::make(const MessageFileData& data) const { return std::make_shared<EventFlowAsset>(data); }

struct EventTimeline {
    EventTimeline(const EventFlow& flow, int index);
    EventTimeline(const EventTimelineData* data, const std::shared_ptr<EventFlowAsset>& file) : EventTimeline(std::shared_ptr<EventFlowAsset>(file), data) {}
    void clear();
    EventTimeline(const std::shared_ptr<EventFlowAsset>& file, const EventTimelineData* data);      // 0x10a0ba0
    std::shared_ptr<EventFlowAsset> mFile;
    const EventTimelineData* mData;
};
using EventFlowPointer = std::shared_ptr<EventFlowAsset>;
inline EventFlowPointer getFile(const EventFlow& flow) { return castAsset<EventFlowAsset>(flow.mFile->getSelf()); }

// The game's copy (0x10a0c00) is counted in a family.
__attribute__((noinline)) void EventTimeline::clear() {
    mFile.reset();
    mData = nullptr;
}
// The game's copy (0x10a0ba0) is counted in a family.
__attribute__((noinline)) EventTimeline::EventTimeline(const EventFlowPointer& file, const EventTimelineData* data) : mFile(file), mData(data) {
    if (!mData || !mFile || mData->mMagic != 0x4e494c54) clear();
}

// OPEN 0x10a8de0 _ZN6engine13EventTimelineC2ERKNS_9EventFlowEi: only the place of one block (13 words with the rows of the copy of the pointer 1000 1000 and castAsset 1000 600 1000; about 120 other counts and five ways to write the cast tried)
USED EventTimeline::EventTimeline(const EventFlow& flow, int index) : EventTimeline(flow.mData->mTimelines[index], getFile(flow)) {}

// Goes over the timelines of a file. Each one is made when it is asked for.
struct EventTimelineIterator {          // size 0x40
    EventTimelineIterator(std::function<EventTimeline(int)> make, long index) : mIndex(index), mMake(make) {}
    EventTimelineIterator(const EventTimelineIterator& other, long index);
    EventTimelineIterator(const EventTimelineIterator& other) : mIndex(other.mIndex), mMake(other.mMake) {}
    long mIndex;
    std::function<EventTimeline(int)> mMake;        // +0x10
};
// 0x10a8bf0 _ZN6engine21EventTimelineIteratorC2ERKS0_l
__attribute__((noinline)) EventTimelineIterator::EventTimelineIterator(const EventTimelineIterator& other, long index) : EventTimelineIterator(other.mMake, index) {}
struct EventTimelineRange {             // size 0x80
    EventTimelineRange(EventTimelineIterator begin, EventTimelineIterator end);
    EventTimelineIterator mBegin;
    EventTimelineIterator mEnd;         // +0x40
};
// 0x10a8ca0 _ZN6engine18EventTimelineRangeC2ENS_21EventTimelineIteratorES1_
__attribute__((noinline)) EventTimelineRange::EventTimelineRange(EventTimelineIterator begin, EventTimelineIterator end) : mBegin(begin), mEnd(end) {}
// 0x10a8950 _ZN6engine12getTimelinesERKNS_9EventFlowE
__attribute__((noinline)) EventTimelineRange getTimelines(const EventFlow& flow) {
    EventTimelineIterator begin([&flow](int index) { return EventTimeline(flow, index); }, 0);
    EventTimelineIterator end(begin, flow.mData->getTimelineCount());
    return EventTimelineRange(begin, end);
}
USED void useTimelines(EventTimelineRange* out, const EventFlow* const* flows) {
    new (&out[0]) EventTimelineRange(getTimelines(*flows[0]));
    new (&out[1]) EventTimelineRange(getTimelines(*flows[1]));
}
}  // namespace engine
