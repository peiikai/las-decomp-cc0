#pragma once
// The game's own type check (the game is built without RTTI) and the base of its actors. All names are guesses.
#include <functional>
#include <memory>

template <class T> struct TypeOf;

struct Type {
    Type() {}                                    // not constexpr: every type object is set up on first use
    virtual bool equals(const Type& t) const { return this == &t; }   // 0x118c0
};

// A type whose object also equals its base type's object (0x17a140, 0x7b870).
template <class T, class Base>
struct TypeWithBase : Type {
    bool equals(const Type& t) const override { return this == &t || TypeOf<Base>::get().equals(t); }
};

template <class T>
struct TypeOf : Type {
    static const Type& get() { static TypeOf type; return type; }
};

// The type objects of the shared base classes are made in one source file each; other files see only the declaration, so
// the calls to Kind::isA() are inlined first and the getters later, at link time. That is how all levels end up in one function (0x17df30, 0x17a260).
template <> const Type& TypeOf<struct Placed>::get();
template <> const Type& TypeOf<struct Moving>::get();
template <> const Type& TypeOf<struct Living>::get();
template <> const Type& TypeOf<struct Enemy>::get();
template <> const Type& TypeOf<struct Drawn>::get();
template <> const Type& TypeOf<struct Entity>::get();
template <> const Type& TypeOf<struct FieldEntity>::get();
template <> const Type& TypeOf<struct Actor>::get();
template <> const Type& TypeOf<struct Listed>::get();
template <> const Type& TypeOf<struct Scenery>::get();
template <> const Type& TypeOf<struct Person>::get();
template <> const Type& TypeOf<struct Speaker>::get();
template <> const Type& TypeOf<struct Villager>::get();

struct Object : std::enable_shared_from_this<Object> {   // the weak pointer to itself is at 0x8
    virtual int getListPriority() const noexcept;         // vtable 0x00: passed on when the object is put into a list
    virtual void v1();
    virtual ~Object();                           // 0x10, 0x18
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual bool isKindOf(const Type& t) const;  // 0x68
    virtual const Type& getType() const;         // 0x70
    virtual void enterLists();                   // 0x78

    std::weak_ptr<Object>& weak_from() const { return *(std::weak_ptr<Object>*)static_cast<const std::enable_shared_from_this<Object>*>(this); }   // weak_from_this is newer

    char _18[0x28];
    unsigned mFlags;                             // 0x40

    enum : unsigned { cListed = 0x100, cListedLate = 0x200, cUpdateMask = 0x40000117, cUpdate = 0x117, cDead = 0x40000000 };
    bool canUpdate() const { return (mFlags & cUpdateMask) == cUpdate; }
};

// Base classes that most actors share (their type objects are at 0x1cab340, 0x1cab3d0 and 0x1cab3f0).
template <class Self, class Base> struct Kind : Base {
    static const Type& type() { return TypeOf<Self>::get(); }
    static bool isA(const Type& t) { return &t == &type() || Base::isA(t); }
    bool isKindOf(const Type& t) const override { return isA(t); }
    const Type& getType() const override { return type(); }
};
// The names say what is derived from them in the game; none of them is known.
struct Placed : Object {                         // 0x1cab338
    static bool isA(const Type& t) { return &t == &TypeOf<Placed>::get(); }
};
struct Drawn : Kind<Drawn, Placed> {};           // 0x1cab328, 0x1cab3c8
struct Entity : Kind<Entity, Drawn> {};          // 0x1cab348
struct FieldEntity : Kind<FieldEntity, Entity> {};   // 0x1cab3b8
struct Stepper : Drawn {                         // no type object of its own is known; some code only uses this part of the actor
    char _44[0x3c];
    std::function<void(unsigned char, unsigned char)> mOnLeave;   // 0x80
    char _b0[0x1c];
    unsigned short mSteps;                       // 0xcc: one bit for each step of the state that is still open
    char _ce[0xc];
    unsigned char mState;                        // 0xda
    unsigned char mStep;                         // 0xdb: the current step, 0 to 15
    unsigned char _dc;
    unsigned char mIsDone;                       // 0xdd
};
struct Actor : Kind<Actor, Stepper> {            // 0x1cab3f8
    void leaveState() {
        mOnLeave(mStep, mState);
        if (mStep) { mSteps = 0; mStep = 0; _dc = 0; }
    }
};

struct Person : Kind<Person, FieldEntity> {};    // 0x1cab4a0
struct Speaker : Kind<Speaker, Person> {};       // 0x1caccd8
struct Villager : Kind<Villager, Speaker> {};    // 0x1cae060: 85 classes derive from it
struct Scenery : Kind<Scenery, Drawn> {};        // 0x1cab510
struct Moving : Kind<Moving, Placed> {};         // 0x1cab3c8
struct Living : Kind<Living, Moving> {};         // 0x1cab3e8
struct Enemy : Kind<Enemy, Living> {};           // 0x1cab400

struct Listed : Kind<Listed, Scenery> {           // another base, only seen in the code that puts objects into a list
    char _44[0x68];
    int mListPriority;                           // 0xac
};

struct Job;                                      // what a list entry's function returns
struct JobPtr { Job* job = nullptr; JobPtr() {} JobPtr(JobPtr&& o) : job(o.job) { o.job = nullptr; } ~JobPtr(); };

// An ordered list of functions, one for each object.
struct ObjectList {
    char _0[0xf8];
    // Capturing the reference makes the lambda hold a const shared_ptr, so storing it copies the pointer a second time.
    template <class T> void add(const std::shared_ptr<T>& p) {
        p->mFlags |= Object::cListed;
        int priority = p->getListPriority();
        insert(p.get(), [p]() -> JobPtr { if (p->canUpdate()) p->update(); return JobPtr(); }, priority);
    }
    template <class T> void addDefault(const std::shared_ptr<T>& p) {
        p->mFlags |= Object::cListed;
        int priority = p->mListPriority;
        insert(p.get(), [p]() -> JobPtr { if (p->canUpdate()) p->update(); return JobPtr(); }, priority);
    }
    template <class T> void addLate(const std::shared_ptr<T>& p) {       // the third list has a flag of its own (0x66d00)
        p->mFlags |= Object::cListedLate;
        int priority = p->getListPriority();
        insert(p.get(), [p]() -> JobPtr { if (p->canUpdate()) p->update(); return JobPtr(); }, priority);
    }
    void insert(Object* const& key, const std::function<JobPtr()>& call, int priority);
};

// Owner of the lists: created on first use (0xfac140), deleted at exit (0xfacb00).
struct ObjectManager {
    ObjectManager();
    ~ObjectManager();
    static void destroy(ObjectManager* p);       // 0xfacb00
    static ObjectManager& instance() {
        if (!sInstance) {
            sInstance.reset(new ObjectManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }

    template <class T> void enter(const std::shared_ptr<T>& p) { mLists[1].add(p); }
    template <class T> void enterDefault(const std::shared_ptr<T>& p) { mLists[1].addDefault(p); }
    template <class T> void enterLate(const std::shared_ptr<T>& p) { mLists[2].addLate(p); }
    template <class T> void enterNone(const std::shared_ptr<T>&) {}

    void* _0;
    ObjectList mLists[7];                        // 0x8, 0x100, 0x1f8, 0x2f0, 0x3e8, 0x4e0, 0x5d8
    size_t mEntered;                             // 0x6d0: objects entered so far
    void* _6d8;
    static std::unique_ptr<ObjectManager, void (*)(ObjectManager*)> sInstance;   // 0x1cc6d98
};

template <class T> std::shared_ptr<T> dynamicPointerCast(const std::shared_ptr<Object>& p) {
    Object* o = p.get();
    const Type& type = TypeOf<T>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<T>(p, static_cast<T*>(o));
    return std::shared_ptr<T>();
}

template <class T> std::shared_ptr<T> sharedFrom(const std::weak_ptr<Object>& p) {
    return dynamicPointerCast<T>(std::shared_ptr<Object>(p));
}
