// The game's type information, used in place of RTTI. Names are guesses.
// A type object knows its base class (its vtable is one per base class, not one per class), and every class has a static check that
// compares with its own object first and then asks the base class.
#pragma once

struct TypeInfo {
    TypeInfo() {}                               // not constexpr: every object is set up on first use
    virtual bool derivesFrom(const TypeInfo* t) const = 0;
};
struct RootType : TypeInfo {                    // vtable 0x1b50908
    RootType() {}
    bool derivesFrom(const TypeInfo* t) const override { return this == t; }                    // 0x00118c0
};
template <class Base> struct DerivedType : TypeInfo {
    DerivedType() {}
    bool derivesFrom(const TypeInfo* t) const override { return this == t || Base::type()->derivesFrom(t); }     // e.g. 0x001f970
};

#define TYPE_FUNCTIONS(Class, Type) \
    static const TypeInfo* type() { static const Type info; return &info; } \
    virtual bool isKindOf(const TypeInfo* t) const { return check(t); } \
    virtual const TypeInfo* getType() const { return type(); }
#define ROOT_TYPE(Class) \
    static bool check(const TypeInfo* t) { return t == type(); } \
    TYPE_FUNCTIONS(Class, RootType)
#define DERIVED_TYPE(Class, Base) \
    static bool check(const TypeInfo* t) { return t == type() || Base::check(t); } \
    TYPE_FUNCTIONS(Class, DerivedType<Base>)
// The checks of the base classes are part of every check below them, also in classes that never ran while the profile was recorded.
// The profile alone does not give that, so they are taken to be forced (a guess).
#define DERIVED_BASE_TYPE(Class, Base) \
    static __attribute__((always_inline)) bool check(const TypeInfo* t) { return t == type() || Base::check(t); } \
    TYPE_FUNCTIONS(Class, DerivedType<Base>)
