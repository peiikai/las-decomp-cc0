#pragma once

// The game's own runtime type information. Every class has one static object that knows the base class.
// All names are ours.
class TypeInfo {
public:
    TypeInfo() {}  // not constexpr: the objects are created on first use
    // Whether this is the given type or derives from it.
    virtual bool isDerived(const TypeInfo* type) const = 0;
};

class RootTypeInfo : public TypeInfo {
public:
    bool isDerived(const TypeInfo* type) const override { return this == type; }
};

template <class Base>
class DerivedTypeInfo : public TypeInfo {
public:
    bool isDerived(const TypeInfo* type) const override { return this == type || Base::staticTypeInfo()->isDerived(type); }
};

#define TYPE_INFO_ROOT(CLASS)                                                                    \
    static const TypeInfo* staticTypeInfo() {                                                    \
        static const RootTypeInfo info;                                                          \
        return &info;                                                                            \
    }                                                                                            \
    static bool checkType(const TypeInfo* type) { return type == staticTypeInfo(); }              \
    virtual bool isType(const TypeInfo* type) const { return CLASS::checkType(type); }           \
    virtual const TypeInfo* typeInfo() const { return CLASS::staticTypeInfo(); }

#define TYPE_INFO(CLASS, BASE)                                                                   \
    static const TypeInfo* staticTypeInfo() {                                                    \
        static const DerivedTypeInfo<BASE> info;                                                 \
        return &info;                                                                            \
    }                                                                                            \
    static bool checkType(const TypeInfo* type) {                                                \
        if (type == staticTypeInfo()) return true;                                               \
        return BASE::checkType(type);                                                            \
    }                                                                                            \
    bool isType(const TypeInfo* type) const override { return CLASS::checkType(type); }          \
    const TypeInfo* typeInfo() const override { return CLASS::staticTypeInfo(); }
