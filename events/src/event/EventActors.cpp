// level: O3
// The actors of the running game that take part in an event. All names are guesses.
#include <algorithm>
#include "event/EventSystem.h"
#include "event/TimelinePlayer.h"
#include "game/LoadManager.h"
#include "game/Transform.h"
#include "game/World.h"
#include "util/SharedCast.h"

namespace event {

// event/common.evhb: every actor name with its parent, whose actions and queries it understands too.
class HierarchyFile : public Type_1cab4d0, public std::enable_shared_from_this<HierarchyFile> {  // Type_1cb2420
public:
    struct Entry {
        const char* mName;
        uint32_t mLength;
        uint32_t mParent;
    };
    TYPE_INFO(HierarchyFile, Type_1cab4d0);

    static constexpr uint32_t cNone = 0xffffffff;
    uint32_t numberOf(const ore::StringView& name) const {
        auto found = mNumbers.find(name);
        return found == mNumbers.end() ? cNone : found->second;
    }

    evfl::ActorId idOf(const Entry& entry) noexcept { return evfl::ActorId(shared_from_this(), entry.mName, entry.mLength); }

    char _18[0x70];
    const Entry* mEntries;                                                                     // 0x88
    std::unordered_map<ore::StringView, uint32_t, ore::StringViewHash, ore::StringViewEqual> mNumbers;  // 0x90
};

}  // namespace event

// numberOf()'s search.
// NON_MATCHING 0x0824eb0 _ZNKSt3__112__hash_tableINS_17__hash_value_typeIN3ore10StringViewEjEENS_22__unordered_map_hasherIS3_S4_NS2_14StringViewHashELb1EEENS_21__unordered_map_equalIS3_S4_NS2_15StringViewEqualELb1EEENS_9allocatorIS4_EEE4findIS3_EENS_21__hash_const_iteratorIPNS_11__hash_nodeIS4_PvEEEERKT_: 55 words, rows

// The files that are loaded or being loaded.
class FileManager {
public:
    struct File {
        std::shared_ptr<event::FileLoading> mLoading;     // 0x00, only while it loads
        std::shared_ptr<event::Type_1cab4d0> mResource;  // 0x10
    };
    char _00[8];
    std::unordered_map<evfl::ActorId, File, evfl::ActorId::Hash, evfl::ActorId::Equal> mFiles;  // 0x08
};

namespace event {

static inline std::shared_ptr<HierarchyFile> waitForFile(FileLoading* loading) {
    loading->wait();
    return castTo<HierarchyFile>(loading->mResult);
}

// 0x080fd10 _ZN5event17findHierarchyFileEP11FileManagerRKN3ore10StringViewE
std::shared_ptr<HierarchyFile> findHierarchyFile(FileManager* files, const ore::StringView& name) {
    auto found = files->mFiles.find(name);
    if (found == files->mFiles.end()) return nullptr;
    FileManager::File& file = found->second;
    FileLoading* loading = file.mLoading.get();
    if (!loading) return castTo<HierarchyFile>(file.mResource);
    return waitForFile(loading);
}

ActionHandler resolveActorAction(const ore::StringView& name, Actor* actor);  // 0x011aca0, a guess
QueryHandler resolveActorQuery(const ore::StringView& name, Actor* actor);   // 0x01049a0, a guess

// 0x08103b0 _ZN5event12connectActorEPNSt3__113unordered_mapIN4evfl7ActorIdENS2_13ActorHandlersENS3_4HashENS3_5EqualENS0_9allocatorINS0_4pairIKS3_S4_EEEEEERKN3ore10StringViewE
void connectActor(evfl::ActorBindings* bindings, const ore::StringView& name) {
    registerSystem(bindings, name, [](const ore::StringView* n) { return resolveActorAction(*n, *reinterpret_cast<Actor* const*>(reinterpret_cast<const char*>(n) + 0x20)); },
                   [](const ore::StringView* n) { return resolveActorQuery(*n, *reinterpret_cast<Actor* const*>(reinterpret_cast<const char*>(n) + 0x20)); });
}

// Under its own name and those of all parents.
// 0x080ff60 _ZN5event8addNamesEPNS_11EventPlayerERKNSt3__110shared_ptrINS_13HierarchyFileEEERKN3ore10StringViewESB_RKNS3_I5ActorEE
void addNames(EventPlayer* player, const std::shared_ptr<HierarchyFile>& file, const ore::StringView& name, const ore::StringView& subName,
              const std::shared_ptr<Actor>& actor) {
    Actor* object = actor.get();
    evfl::addActor(&player->mBindings, name, {}, object);
    if (!subName.empty()) evfl::addActor(&player->mBindings, name, subName, actor.get());
    connectActor(&player->mBindings, name);

    uint32_t number = file->numberOf(name);
    if (number == HierarchyFile::cNone) return;
    const HierarchyFile::Entry* entries = file->mEntries;
    uint32_t parent = entries[number].mParent;
    if (parent == HierarchyFile::cNone) return;
    evfl::ActorId id = file->idOf(entries[parent]);
    addNames(player, file, id.name(), subName, actor);
}

static inline bool isAvailable(std::shared_ptr<Actor> actor) { return actor && !(actor->mFlags & Actor::FLAG_REMOVED); }

// 0x080f7d0 _ZN5event13registerActorEPNS_11EventPlayerERKNSt3__110shared_ptrI5ActorEE
void registerActor(EventPlayer* player, const std::shared_ptr<Actor>& actor) {
    if (!isAvailable(actor)) return;
    const NamedActor* named = static_cast<const NamedActor*>(actor.get());
    if (named->mEventName.mSize == 0) return;
    std::shared_ptr<HierarchyFile> file = findHierarchyFile(LoadManager::instance().mFiles.get(), "event/common.evhb");
    addNames(player, file, ore::StringView(named->mEventName.mText, named->mEventName.mSize),
             ore::StringView(named->mEventSubName.mText, named->mEventSubName.mSize), actor);
    player->mParticipants.emplace(actor.get(), actor);
}

// 0x080ebb0 _ZN5event14registerPlayerEPNS_11EventPlayerE
void registerPlayer(EventPlayer* player) {
    std::shared_ptr<Zone> zone = World::instance().mZone;
    registerActor(player, zone->player());
}

// 0x080ed90 _ZN5event12hasCompanionEPKNS_11EventPlayerE
bool hasCompanion(const EventPlayer* player) {
    ActorRange actors = listActors(player->mRun.get());
    return std::any_of(actors.begin(), actors.end(), [](ActorEntry actor) { return actor.name() == "companion"; });
}

// 0x080f160 _ZN5event17registerCompanionEPNS_11EventPlayerE
void registerCompanion(EventPlayer* player) {
    std::shared_ptr<Zone> zone = World::instance().mZone;
    std::shared_ptr<Companion> companion = zone->companion();
    if (!companion) return;
    switch (companion->kind()) {
        case 1: registerActor(player, companion->state()->actor()); break;
        case 3: registerActor(player, companion->state()->actor()); break;
        case 4: registerActor(player, companion->state()->actor()); break;
        case 2: registerActor(player, companion->state()->actor()); break;
    }
}

}  // namespace event
