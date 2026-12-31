#pragma once
#include <array>
#include <functional>
#include <memory>
#include "util/TypeInfo.h"

// All names in this file are ours.

class Task {
public:
    virtual ~Task();
};

// Calls its objects every frame, in order of priority.
class UpdateList {
public:
    using Callback = std::function<std::unique_ptr<Task>()>;

    template <class T>
    void add(const std::shared_ptr<T>& object) {
        object->mFlags |= SceneObject_InUpdateList;
        int priority = object->priority();
        // The const reference makes the captured pointer const, so moving the lambda copies it.
        insert(object.get(), [object]() -> std::unique_ptr<Task> {
            if ((object->mFlags & SceneObject_UpdateMask) == SceneObject_UpdateReady) object->update();
            return nullptr;
        }, priority);
    }

    enum : unsigned {
        SceneObject_InUpdateList = 0x100,
        SceneObject_UpdateReady = 0x117,
        SceneObject_UpdateMask = 0x40000117,
    };

    void remove(const void* const& key);  // 0x0e4670
    bool insert(const void* const& key, const Callback& callback, int priority);  // 0x321e0

    char _0[0xf8];
};

// What a class can ask for.
struct NoList {};
struct InUpdateList {};

class SceneObject;

// Knows every object of the scene, sorted by what they want to be called for.
class ObjectManager {
public:
    ObjectManager();
    static void destroy(ObjectManager* manager);
    static void started(const std::shared_ptr<SceneObject>& object);
    void start(std::shared_ptr<SceneObject> object);
    void forget(SceneObject* object);

    static ObjectManager& instance() {
        if (!sInstance) sInstance = Instance(new ObjectManager, &destroy);
        return *sInstance;
    }

    template <class T>
    void add(const std::shared_ptr<T>& object) { add(object, typename T::Lists()); }

private:
    template <class T>
    void add(const std::shared_ptr<T>&, NoList) {}
    template <class T>
    void add(const std::shared_ptr<T>& object, InUpdateList) { mUpdate.add(object); }

    using Instance = std::unique_ptr<ObjectManager, void (*)(ObjectManager*)>;
    static Instance sInstance;

    char _0[8];
    UpdateList mStart;    // 0x8
    UpdateList mUpdate;   // 0x100
    UpdateList mUpdate2;  // 0x1f8
    UpdateList mList3, mList4, mList5;

public:
    UpdateList mFinish;   // 0x5d8

private:
    size_t mStarted;      // 0x6d0

public:
    bool mClosing;        // 0x6d8
};

// The object as a T, or nullptr if it is not one.
template <class T, class U>
T* typeCast(U* object) {
    const TypeInfo* type = T::staticTypeInfo();
    if (object && object->isType(type)) return static_cast<T*>(object);
    return nullptr;
}

// The object as a T, or empty if it is not one. The object must still exist: throws std::bad_weak_ptr if not.
template <class T, class U>
std::shared_ptr<T> lockAs(U& self) {
    std::shared_ptr<U> object = self.shared_from_this();
    if (T* result = typeCast<T>(object.get())) return std::shared_ptr<T>(object, result);
    return nullptr;
}

// The same for an object that is already held.
template <class T, class U>
std::shared_ptr<T> pointerCast(const std::shared_ptr<U>& object) {
    if (T* result = typeCast<T>(object.get())) return std::shared_ptr<T>(object, result);
    return nullptr;
}

// Base class of everything that lives in a scene.
// Its life: create, registerSelf, onStart, ready, activate; and back: remove (deactivate, onRemove), then finish from the
// manager's list.
class alignas(16) SceneObject : public std::enable_shared_from_this<SceneObject> {
public:
    enum : unsigned {
        FLAG_ENABLED = 0x7,  // three conditions that others set
        FLAG_STARTED = 0x8,
        FLAG_READY = 0x10,
        FLAG_REMOVED = 0x40000000,
        FLAG_FINISHED = 0x80000000,
    };

    SceneObject();
    virtual int priority() const { return 0; }
    virtual void finish() = 0;
    virtual ~SceneObject() {}
    virtual void onStart() {}
    virtual void onReady() {}
    virtual void onRemove() {}
    virtual void onFinish() {}
    virtual void onActivate() {}
    virtual void onDeactivate() {}
    virtual void activeChanged() {
        if (isActive()) onActivate();
        else onDeactivate();
    }
    virtual void remove(bool now);
    virtual void leaveLists() noexcept;
    TYPE_INFO_ROOT(SceneObject);
    virtual void registerSelf() = 0;

    bool isActive() const { return (mFlags & (FLAG_REMOVED | FLAG_READY | FLAG_ENABLED)) == (FLAG_READY | FLAG_ENABLED); }

    void start() {
        if (mFlags & (FLAG_STARTED | FLAG_REMOVED)) return;
        registerSelf();
        onStart();
        if (!(mFlags & FLAG_REMOVED)) mFlags |= FLAG_STARTED;
    }
    void remove();  // now, if the game is closing

    // 0x8: the weak pointer of enable_shared_from_this
    char _18[0x28];
    unsigned mFlags;  // 0x40
    char _44[0x24];
    std::array<struct HitRecord, 8>* mHits;  // 0x68, only used by some classes, a guess
    unsigned mLastHit;                       // 0x70
    char _74[0x2c];
    unsigned short mKind;                    // 0xa0, the number of the class, see ActorKind
    char _a2[10];
    int mPriority;    // 0xac
};

// Looks through the children of an object for one that passes the filter.
std::shared_ptr<SceneObject> findChild(class Actor* parent,
                                       const std::function<bool(const std::shared_ptr<SceneObject>&)>& filter);  // 0x0fa99f0

// The first child that is a T and passes the filter.
template <class T>
std::shared_ptr<T> findChild(Actor* parent, std::function<bool(const std::shared_ptr<T>&)> filter) {
    std::shared_ptr<SceneObject> found = findChild(parent, [filter](const std::shared_ptr<SceneObject>& object) {
        std::shared_ptr<T> child = pointerCast<T>(object);
        return child && filter(child);
    });
    return pointerCast<T>(found);
}

// Calls the function for the children of an object until it returns false.
void visitChildren(Actor* parent, const std::function<bool(const std::shared_ptr<SceneObject>&)>& function);  // 0x0fa8f20

// The same for the children that are a T.
template <class T>
void visitChildren(Actor* parent, std::function<bool(const std::shared_ptr<T>&)> function) {
    visitChildren(parent, [function](const std::shared_ptr<SceneObject>& object) {
        std::shared_ptr<T> child = pointerCast<T>(object);
        return !child || function(child);
    });
}

template <class T>
std::shared_ptr<const T> findChild(const Actor* parent, std::function<bool(const std::shared_ptr<const T>&)> filter) {
    return findChild<T>(const_cast<Actor*>(parent), [filter](const std::shared_ptr<T>& child) { return filter(child); });
}

// For the body of a class: puts the object on the lists of the manager that it needs.
#define REGISTER_SELF(CLASS, LISTS)                                                              \
    using Lists = LISTS;                                                                         \
    void registerSelf() override { ObjectManager::instance().add(lockAs<CLASS>(static_cast<SceneObject&>(*this))); }

// The same for a class whose registerSelf is not in its header.
#define DEFINE_REGISTER_SELF(CLASS) \
    void CLASS::registerSelf() { ObjectManager::instance().add(lockAs<CLASS>(static_cast<SceneObject&>(*this))); }
