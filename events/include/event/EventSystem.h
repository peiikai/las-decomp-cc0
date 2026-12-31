#pragma once
#include <functional>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include "event/EventArgs.h"

class Actor;

namespace evfl {

// One actor of a flow: the event systems register under a name such as "EventFlags" or "Dialog".
struct ActorId {
    ActorId(const ore::StringView& name) : mName(name) {}
    ActorId(const std::shared_ptr<void>& owner, const ore::StringView& name) : mOwner(owner), mName(name) {}
    ActorId(const std::shared_ptr<void>& owner, const char* name, size_t length) : mOwner(owner), mName(name, length, ore::StringView::cChecked) {}
    ore::StringView name() const { return mName; }

    std::shared_ptr<void> mOwner;  // 0x00, empty for the event systems
    ore::StringView mName;         // 0x10

    struct Hash {
        size_t operator()(const ActorId& id) const noexcept { return ore::hashFnv1a(id.mName); }
    };
    struct Equal {
        bool operator()(const ActorId& a, const ActorId& b) const noexcept { return ore::isSameKey(a.mName, b.mName); }
    };
};

// What the flow player looks up for an actor: functions that turn an action or query name into its handler.
struct ActorHandlers {
    void* _00 = nullptr;
    std::unordered_set<std::shared_ptr<class BindingUser>> _08;  // contents unknown, nearly always empty
    std::function<event::ActionHandler(const ore::StringView*)> mActionResolver;  // 0x30
    std::function<event::QueryHandler(const ore::StringView*)> mQueryResolver;    // 0x60
};

using ActorBindings = std::unordered_map<ActorId, ActorHandlers, ActorId::Hash, ActorId::Equal>;

// Adds an actor to the ones a flow can use. The second name and the last parameter are always empty here.
void addActor(ActorBindings* bindings, const ore::StringView& name, const ore::StringView& name2, void* _3);  // 0x10888c0
inline void addActor(ActorBindings* bindings, const ore::StringView& name) { addActor(bindings, name, {}, nullptr); }

}  // namespace evfl

namespace event {

class FlowRun;

// An actor that a flow names.
struct ActorEntry {
    struct Text {
        uint16_t mLength;
        char mText[1];
    };
    struct Data {
        const char* _00;
        const Text* mName;  // 0x08
    };
    ore::StringView name() const { return id().mName; }
    evfl::ActorId id() const { return evfl::ActorId(mOwner, ore::StringView(mData->mName->mText, mData->mName->mLength)); }

    std::shared_ptr<void> mOwner;  // 0x00, the file
    const Data* mData;             // 0x10
};

// The actors of a flow. A function makes an entry from the place in a hash table.
class ActorRange {
public:
    using Place = std::unordered_set<const void*>::const_iterator;  // of a hash table that is not known yet
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = ActorEntry;
        using difference_type = ptrdiff_t;
        using pointer = const ActorEntry*;
        using reference = const ActorEntry&;

        const ActorEntry& operator*() const noexcept { return mGet(mPlace); }
        Iterator& operator++() {
            ++mPlace;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return mPlace != other.mPlace; }

    private:
        Place mPlace;                                   // 0x00
        std::function<const ActorEntry&(Place)> mGet;  // 0x10
    };
    Iterator begin() const { return mBegin; }
    Iterator end() const { return mEnd; }

private:
    Iterator mBegin;  // 0x00
    Iterator mEnd;    // 0x40
};
ActorRange listActors(const FlowRun* run);  // 0x1091700

// Plays an event flow (class and member names are guesses).
class EventPlayer : public std::enable_shared_from_this<EventPlayer> {
public:
    // An actor of the running game that takes part.
    struct Participant {
        Participant(const std::shared_ptr<Actor>& actor) : mActor(actor) {}

        std::shared_ptr<void> _00;
        std::weak_ptr<Actor> mActor;  // 0x10
    };

    EventPlayer(const ore::StringView& entry, const ore::StringView& name);  // 0x080d620
    ~EventPlayer();  // 0x080cbd0
    static std::shared_ptr<EventPlayer> create(const ore::StringView& entry, const ore::StringView& name);  // 0x080d580
    bool isParticipant(const std::shared_ptr<Actor>& actor) const;  // 0x081aac0
    void registerSystems();

    std::shared_ptr<FlowRun> mRun;                                  // 0x10
    std::shared_ptr<void> _20;                                      // 0x20
    char _30[0x10];
    std::shared_ptr<class PlayerExtra> _40;                                      // 0x40
    evfl::ActorBindings mBindings;                                  // 0x50
    std::unordered_map<Actor*, Participant> mParticipants;  // 0x78
    char _a0[0xb0];
    std::function<void(int)> _150;                                     // 0x150
    char _180[0x10];
};
static_assert(__builtin_offsetof(EventPlayer, _150) == 0x150, "layout");

// Connects a system's two resolvers. The game has this code inlined for most systems, in 0x080db00.
template <class ActionResolver, class QueryResolver>
inline void registerSystem(evfl::ActorBindings* bindings, const ore::StringView& name, ActionResolver action, QueryResolver query) {
    evfl::ActorId id(name);
    if (bindings->find(id) == bindings->end()) return;
    evfl::ActorHandlers& binding = (*bindings)[id];
    binding.mActionResolver = action;
    binding.mQueryResolver = query;
}

}  // namespace event
