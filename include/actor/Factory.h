// Creating objects by name, alone in a world or as the child of another object. Names are guesses; offsets from the game.
#pragma once
#include <unordered_map>
#include "lib/actor.h"
#include "lib/states.h"

// A name as the engine passes it. The copy constructor copies the two fields one by one (as in util/StringView.h, which has none).
struct Name {
    Name(const Name& o) : mData(o.mData), mLength(o.mLength) {}
    constexpr Name(const char* data, size_t length) : mData(data), mLength(length) {}
    const char* data() const { return mData; }
    size_t size() const { return mLength; }
    bool isValid() const { return mLength > 0 && mLength < 0x20; }

    const char* mData;
    size_t mLength;
};

struct NameHash {               // FNV-1a
    size_t operator()(const Name& s) const {
        size_t h = 0xcbf29ce484222325;
        for (size_t i = 0; i < s.size(); i++) h = (h ^ (unsigned char)s.data()[i]) * 0x100000001b3;
        return h;
    }
};
struct NameEqual {
    bool operator()(const Name& a, const Name& b) const {
        if (!a.data() || !b.data()) return a.data() == b.data();
        if (a.size() != b.size()) return false;
        const char* p = a.data();
        for (const char *q = b.data(), *e = q + b.size(); q < e;)
            if (*p++ != *q++) return false;
        return true;
    }
};

// What every new object is told about its place.
template <class Parent> struct NodeArg {
    NodeArg(const Name& n, const std::shared_ptr<Parent>& p) : name(n), flag(true), parent(p) {}
    Name name;                          // 0x00
    bool flag;                          // 0x10
    std::shared_ptr<Parent> parent;     // 0x18
};

struct ObjectFlags { enum : unsigned { cReady = 8, cDead = 0x40000000, cParentActive = 2, cActiveMask = 0x40000017, cActive = 0x17, cClosed = 0x80000000 }; };

// The game's object interface that the factory uses, on top of lib/actor.h.
struct Node : Object {               // type object at 0x1cab3c8
    bool isActive() const { return (mFlags & ObjectFlags::cActiveMask) == ObjectFlags::cActive; }
    void setParentActive(bool active) {
        bool was = isActive();
        if (active) mFlags |= ObjectFlags::cParentActive;
        else mFlags &= ~ObjectFlags::cParentActive;
        if (was != isActive()) v10();
    }

    __attribute__((noinline)) bool hasChildNamed(const Name& name) const { return mChildren.find(name) != mChildren.end(); }     // 0x0fa9560
    // 0x0fa9780 (not checked)
    __attribute__((noinline)) bool isChild(std::shared_ptr<Object> o) const {
        return o && static_cast<Node*>(o.get())->mParent.lock().get() == sharedFrom<Node>(weak_from()).get();
    }
    bool insertChild(Object* child, Object* before);                    // 0x0faa970

    char _44[4];
    std::weak_ptr<Object> mParent;                                      // 0x48
    std::unordered_map<Name, std::shared_ptr<Object>, NameHash, NameEqual> mChildren;      // 0x58
    Object* mFirstChild;                                                // 0x80
};

// Calls the two set-up functions of a new object once, unless it died before.
inline void setUp(Object* p) {
    if (!(p->mFlags & (ObjectFlags::cReady | ObjectFlags::cDead))) {
        p->enterLists();
        p->v4();
        if (!(p->mFlags & ObjectFlags::cDead)) p->mFlags |= ObjectFlags::cReady;
    }
}

void start(ObjectManager&, const std::shared_ptr<Object>&);     // name and body unknown
void destroy(Object*);                  // 0x0fac040

// Hands a new object to the manager, which will call it in the next update. 0x0fae3a0
__attribute__((noinline)) inline void enter(ObjectManager& m, const std::shared_ptr<Object>& o) {
    m.mEntered++;
    int priority = o->getListPriority();
    m.mLists[0].insert(o.get(), [&m, o]() -> JobPtr { start(m, o); return JobPtr(); }, priority);
}
