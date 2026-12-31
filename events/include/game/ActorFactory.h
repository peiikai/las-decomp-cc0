#pragma once
#include <memory>
#include <unordered_map>
#include "game/ActorKind.h"
#include "game/SceneObject.h"
#include "util/StringView.h"

// Creates the objects of a scene. All names in this file are ours, except those of the actors.

class Scene;

// What is known about an object before it exists: its kind, its place and what the level says about it.
struct alignas(16) ActorParam {
    ActorParam(const ActorParam& other) noexcept;  // 0x0031100
    ~ActorParam();

    char _0[0x1c0];
};

struct ActorInit {
    // The first part of the arguments: under which name an object joins which scene.
    struct Place {
        ore::StringView mName;
        bool _10;
        std::shared_ptr<Scene> mScene;  // 0x18
    };

    ActorInit(const ActorParam* param, const Place& place) : mPlace(place), mParam(*param) {}

    ~ActorInit();  // 0x00319f0

    Place mPlace;
    ActorParam mParam;  // 0x30
};

class Scene {
public:
    struct Hash {
        size_t operator()(const ore::StringView& s) const {
            size_t hash = 0xcbf29ce484222325;
            for (size_t i = 0; i < s.size(); ++i) hash = (hash ^ static_cast<unsigned char>(s.data()[i])) * 0x100000001b3;
            return hash;
        }
    };
    using Names = std::unordered_map<ore::StringView, std::shared_ptr<SceneObject>, Hash>;

    bool isFree(const ore::StringView& name) const {
        if (mObjects.find(name) != mObjects.end()) return mLeaving.find(name) != mLeaving.end();
        return mAdded.find(name) == mAdded.end();
    }
    bool add(const std::shared_ptr<SceneObject>& object);  // 0x0fb3360

    char _0[0x10];
    // The objects by name: those that exist, those about to be added, and those that are leaving.
    Names mObjects;  // 0x10
    Names mAdded;    // 0x38
    Names mLeaving;  // 0x60
};

// The name of a new object: from the level file, or made of its kind and a number.
struct ActorName {
    explicit ActorName(const ActorParam* param);  // 0x0023830

    std::shared_ptr<void> mFile;
    ore::StringView view() const { return mName; }
    ore::StringView mName;  // 0x10
};

inline bool isInScene(std::shared_ptr<const SceneObject> object) { return object && !(object->mFlags & 0x40000000); }

class ActorFactory {
public:
    enum { MAX_NAME = 31 };

    static ActorFactory& instance() {
        if (!sInstance) sInstance = Instance(new ActorFactory(), &destroy);
        return *sInstance;
    }
    static void destroy(ActorFactory* factory) { delete factory; }

    template <class T>
    std::shared_ptr<T> create(const ActorParam* const& param, const std::shared_ptr<Scene>& scene, const ore::StringView& name);

private:
    using Instance = std::unique_ptr<ActorFactory, void (*)(ActorFactory*)>;
    static Instance sInstance;  // 0x1cc6d88

    int mCount = 0;
};

template <class T>
std::shared_ptr<T> makeActor(const ActorParam* const& param, const ActorInit::Place& place) {
    ActorInit init(param, place);
    return std::make_shared<T>(init);
}

template <class T>
std::shared_ptr<T> ActorFactory::create(const ActorParam* const& param, const std::shared_ptr<Scene>& scene, const ore::StringView& name) {
    if (name.size() == 0 || name.size() > MAX_NAME) return nullptr;
    if (!scene->isFree(name)) return nullptr;
    ActorInit::Place place{name, true, scene};
    std::shared_ptr<T> object = makeActor<T>(param, place);
    if (!isInScene(object)) return nullptr;
    object->start();
    if (!isInScene(object)) return nullptr;
    ObjectManager::started(object);
    ++mCount;
    if (scene->add(object)) return object;
    object->remove();
    return nullptr;
}

// The function in the table of actors. Some classes serve several kinds.
template <ActorKind KIND, class T>
std::shared_ptr<SceneObject> createActor(const std::shared_ptr<Scene>& scene, const ActorParam* param) {
    return ActorFactory::instance().create<T>(param, scene, ActorName(param).view());
}
