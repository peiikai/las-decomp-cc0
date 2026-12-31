#pragma once
// Calls that are made once per frame, in groups by priority. A call may start work on another thread and return a
// future for it; the group is then waited for. While the calls are made the list is locked, and changes to it are
// written down and carried out afterwards. The graphics system holds two of them. All names are ours.
#include "engine/WorkQueue.h"
#include "engine/GraphicsResources.h"
#include <atomic>
#include <deque>
#include <functional>
#include <map>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>

namespace engine {

// Calls a function when the scope ends.
class ScopeExit {
public:
    explicit ScopeExit(std::function<void()> function) : mFunction(std::move(function)) {}
    ~ScopeExit() { mFunction(); }
private:
    std::function<void()> mFunction;
};

template <class Key, class... Args> class CallList {
public:
    using Call = std::function<std::future<void>(Args...)>;

    struct Entry {                      // size 0x40
        Call mCall;
        std::future<void> mResult;      // +0x30
    };
    using Group = std::unordered_map<Key, Entry>;
    using Groups = std::map<int, Group>;

    struct Change {                     // size 0x50
        enum Kind { cKind_Add, cKind_Remove, cKind_Clear, cKind_Move };
        Kind mKind;
        Key mKey;
        Call mCall;                     // +0x10
        int mPriority;                  // +0x40
    };

    void add(const Key& key, const Call& call, int priority = 0) {
        if (mKeys.find(key) != mKeys.end()) return;
        mKeys.insert(key);
        if (mLocked) {
            Change change;
            change.mKind = Change::cKind_Add;
            change.mKey = key;
            change.mCall = call;
            change.mPriority = priority;
            mChanges.push_back(std::move(change));
        } else {
            addNow(key, call, priority);
        }
    }
    void remove(const Key& key) {
        if (mKeys.find(key) == mKeys.end()) return;
        mKeys.erase(key);
        if (mLocked) {
            Change change;
            change.mKind = Change::cKind_Remove;
            change.mKey = key;
            mChanges.push_back(std::move(change));
        } else {
            removeNow(key, true);
        }
    }

    void addNow(const Key& key, Call call, int priority) {
        Entry entry{std::move(call), std::future<void>()};
        mGroups[priority].emplace(key, std::move(entry));
    }
    Entry removeNow(Key key, bool dropEmpty) {
        auto place = find(key);
        Entry entry = std::move(place.second->second);
        place.first->second.erase(place.second);
        if (dropEmpty && place.first->second.empty()) mGroups.erase(place.first);
        return std::move(entry);
    }
    void moveNow(const Key& key, int priority) {
        Entry entry = removeNow(key, false);
        addNow(key, std::move(entry.mCall), priority);
    }
    std::pair<typename Groups::iterator, typename Group::iterator> find(const Key& key) {
        for (auto group = mGroups.begin(); group != mGroups.end(); ++group) {
            auto entry = group->second.find(key);
            if (entry != group->second.end()) return std::make_pair(group, entry);
        }
        throw std::runtime_error("内部エラー: イテレータが取得できません.");
    }

    // Makes all calls, one group after the other.
    __attribute__((always_inline)) void run(Args... args) {
        mLocked = true;
        ScopeExit atEnd([this] {        // carries out what was asked for meanwhile
            mLocked = false;
            while (!mChanges.empty()) {
                Change change = mChanges.front();
                mChanges.pop_front();
                switch (change.mKind) {
                case Change::cKind_Add: addNow(change.mKey, std::move(change.mCall), change.mPriority); break;
                case Change::cKind_Remove: removeNow(change.mKey, true); break;
                case Change::cKind_Clear: mGroups.clear(); break;
                case Change::cKind_Move: moveNow(change.mKey, change.mPriority); break;
                }
            }
        });
        for (auto& group : mGroups) {
            int count = 0;
            for (auto& entry : group.second) {
                entry.second.mResult = entry.second.mCall(args...);
                if (entry.second.mResult.valid()) ++count;
            }
            if (count != 0) wait(group.second);
        }
    }
    // Waits for the results of a group and does the work that other threads leave for this one meanwhile.
    void wait(Group& group) {
        WorkQueue& queue = WorkQueue::current();
        std::atomic<bool> done(false);
        mPool.enqueue([&group, &queue, &done] {
            for (auto& entry : group) {
                if (entry.second.mResult.valid()) entry.second.mResult.get();
            }
            queue.post([&done] { done = true; });
        });
        while (!done) {
            queue.wait();
            while (queue.runOne()) {}
        }
    }

    void* mUnknown0;
    Groups mGroups;                     // +0x08
    std::unordered_set<Key> mKeys;      // +0x20
    std::deque<Change> mChanges;        // +0x48
    ThreadPool mPool;                   // +0x78
    bool mLocked;                       // +0xf0
};

// The two lists of the graphics system: calls that set something up, each under its own number, and the steps of a frame.
using SetupCalls = CallList<unsigned long, class CommandBuffer*>;
using DrawCalls = CallList<int, class CommandBuffer*, class GraphicsFrame*>;
inline SetupCalls& setupCalls(GraphicsResources* system) { return *reinterpret_cast<SetupCalls*>(system->mSetupCalls.mData); }
inline DrawCalls& drawCalls(GraphicsResources* system) { return *reinterpret_cast<DrawCalls*>(system->mDrawCalls.mData); }

} // namespace engine
