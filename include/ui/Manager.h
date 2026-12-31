// The object that owns all screens of the user interface (0x1c971c0), and the screens it holds. Names are guesses.
#pragma once
#include <list>
#include <memory>
#include <mutex>
#include "actor/TypeInfo.h"

namespace ui {
// Resources of the user interface (0x1cad7b0); its lock is held while a screen is used.
struct Resources {
    Resources();                                    // 0x10db7f0
    ~Resources();                                   // 0x10db210
    static Resources& instance();                   // in every user at link time; guard 0x1cadf78
    char _00[0x6f8];
    std::recursive_mutex mMutex;                    // 0x6f8
};

struct View {                                       // base of all screens
    ROOT_TYPE(View)                                 // 0x00, 0x08; type 0x1cadf70
    virtual ~View();                                // 0x10, 0x18
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual int kind() const;                       // 0x60
};

// A screen together with the lock that has to be held while it is used.
template <class T> struct Locked {
    Locked() : mLock(Resources::instance().mMutex) {}
    explicit Locked(std::shared_ptr<T> object) : mLock(Resources::instance().mMutex), mObject(object) {}
    Locked(Locked&& other) : mLock(std::move(other.mLock)), mObject(std::move(other.mObject)) {}
    virtual ~Locked() {}
    explicit operator bool() const { return mObject != nullptr; }
    std::shared_ptr<T> get() const { return mObject; }

    std::unique_lock<std::recursive_mutex> mLock;    // 0x08
    std::shared_ptr<T> mObject;                      // 0x18
};

struct Manager {
    Manager();                                      // 0xecc6e0
    ~Manager();                                     // 0xec04b0
    static Manager& instance() {
        static Manager sInstance;                   // guard 0x1cab1d8
        return sInstance;
    }
    template <class T> Locked<T> find() {
        for (auto& view : mViews) {
            if (view->kind() == T::KIND) return Locked<T>(cast<T>(view));
        }
        return Locked<T>();
    }
    template <class T> static T* cast(View* view) {
        const TypeInfo* type = T::type();
        return view && view->isKindOf(type) ? static_cast<T*>(view) : nullptr;
    }
    template <class T> static std::shared_ptr<T> cast(const std::shared_ptr<View>& view) {
        T* object = cast<T>(view.get());
        return object ? std::shared_ptr<T>(view, object) : std::shared_ptr<T>();
    }
    char _000[0x950];
    std::list<std::shared_ptr<View>> mViews;        // 0x950
};
}
