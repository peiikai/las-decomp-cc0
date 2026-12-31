// How new objects of a level are asked for while the game runs: a record with the kind of the object, its place and up to eight options,
// given to the function at 0x08f5ea0. About a hundred functions of the actors fill in such a record. Names are guesses.
#pragma once
#include "actor/std.h"
#include "lib/actor.h"
#include "nn/Vector3f.h"
#define MAKER __attribute__((noinline)) inline
#define NOESCAPE __attribute__((noescape))                          // the real bodies do not keep the address of the result

#define HAS_QUATERNION
namespace nn { namespace util {
struct Quaternion {
    typedef float Lanes __attribute__((neon_vector_type(4)));
    Quaternion() {}
    Lanes mValue;
    __attribute__((visibility("default"))) static const Quaternion ConstantIdentity;
};
inline Vector3f operator+(const Vector3f& a, const Vector3f& b) { Vector3f r; r.mValue = a.mValue + b.mValue; return r; }
}}

namespace birth {
using nn::util::Vector3f;
using nn::util::Quaternion;
inline unsigned bitsOf(float f) { unsigned bits; __builtin_memcpy(&bits, &f, sizeof bits); return bits; }
struct Option {                                                     // a number, a yes or no, or a text of the pool
    enum Kind : unsigned char { cNone, cBool, cFloat, cInt, cId, cText };
    Option() : mKind(cNone) {}
    int asInt() const { return mKind == cInt ? mInt : 0; }
    void set(Kind kind, unsigned bits) { mKind = kind; mId = bits; }
    void operator=(int n) { mKind = cInt; mInt = n; }
    void operator=(float f) { mKind = cFloat; mFloat = f; }
    void operator=(bool b) { mKind = cBool; mBool = b; }
    void operator=(unsigned n) { mKind = cId; mId = n; }
    union { int mInt; float mFloat; bool mBool; unsigned mId; };
    Kind mKind;                                                     // 0x4
};
struct Options { ~Options(); Option mAt[8]; };                      // 0x001d3b0
template <int N> struct Given : Object {};                          // guess: a file or an actor the new object is given
struct Links {                                                      // 0x001d190
    ~Links();
    template <int N> std::shared_ptr<Given<N>>& at(int i) { return reinterpret_cast<std::shared_ptr<Given<N>>&>(mAt[i]); }
    std::shared_ptr<Object> mAt[8];
};
struct Links2 { ~Links2(); std::shared_ptr<Object> mAt[8]; };       // 0x001cf70
struct Spot {
    void move(const Vector3f& by) noexcept;                         // in a file of its own, see spots.cpp
    Vector3f mAt; Quaternion mTurn; Vector3f mSize;
};
template <int N> struct Part : Object {};                           // guess; the number says whose run counts it has
template <int N> struct Mate : Object {};
template <int N> struct Owner : Part<N> {};
template <int N> struct Birth {
    Birth(unsigned short kind, int number) : mKind(kind), mNumber(number) {}
    Birth(unsigned short kind, int number, const Spot& spot) : mKind(kind), mNumber(number), mSpot(spot) {}
    void setSpot(Spot spot) { mSpot = spot; }
    void setParent(std::shared_ptr<Owner<N>> p) { mParent = p; }
    void* mFrom = nullptr;                                          // the entry of the level file, if it comes from one
    unsigned short mKind;                                           // 0x008
    int mNumber;                                                    // 0x00c
    Options mOptions;                                               // 0x010
    Links mLinks;                                                   // 0x050
    Links2 mLinks2;                                                 // 0x0d0
    std::shared_ptr<Part<N>> _150;
    std::shared_ptr<Mate<N>> _160;
    void* _170 = nullptr;
    Spot mSpot{Vector3f::ConstantZero, Quaternion::ConstantIdentity, Vector3f::ConstantOne};      // 0x180
    std::weak_ptr<Part<N>> mParent;                                 // 0x1b0
};

template <int N> struct Level : Object {};
template <int N> struct Born : Object {};                           // what comes back, of any class
template <int N> void bearInto(NOESCAPE std::shared_ptr<Born<N>>* out, const std::shared_ptr<Level<N>>& level, NOESCAPE const Birth<N>& birth);
template <int N> MAKER std::shared_ptr<Born<N>> bear(const std::shared_ptr<Level<N>>& level, const Birth<N>& birth) { std::shared_ptr<Born<N>> made; bearInto(&made, level, birth); return made; }     // 0x08f5ea0
template <class T, int N> std::shared_ptr<T> childOf(const std::shared_ptr<Born<N>>& p) {           // dynamicPointerCast of lib/actor.h
    Object* o = p.get();
    const Type& type = TypeOf<T>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<T>(p, static_cast<T*>(o));
    return std::shared_ptr<T>();
}

struct Self { Object* object; void* count; };                       // the two halves of a weak_ptr, handed over one by one
struct Words { Words(const char* text, size_t length) : mText(text), mLength(length) {} const char* mText; size_t mLength; };
template <int N> struct Effect {                                    // guess: something shown on an actor
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6(); virtual void e7(); virtual void e8(); virtual void e9();
    virtual void update();
    void disable(unsigned flag) noexcept { bool wasOn = (mFlags & 0x40000017) == 0x17; mFlags &= ~flag; if (wasOn) update(); }
    char _8[0x38];
    unsigned mFlags;                                                // 0x40
};
struct Body {                                                       // the component that knows where an actor is
    const Vector3f& position() const noexcept { if (mIsMoved) const_cast<Body*>(this)->refresh(); return mSpot.mAt; }
    const Spot& spot() const noexcept { if (mIsMoved) const_cast<Body*>(this)->refresh(); return mSpot; }
    void refresh();                                                 // 0x0fb63e0
    char _0[0xb0];
    Spot mSpot;                                                     // 0x0b0
    bool mIsMoved;                                                  // 0x0e0
    __attribute__((visibility("hidden"))) static const Spot sNowhere;         // 0x1cc6e10
};
}
struct Players {                                                    // the class of actor/PlayerManager.h; here it is almost never made
    Players();                                                      // 0x0007370
    static void destroy(Players* p);                          // 0x001bcf0
    static Players& instance() {
        if (!sInstance) {
            sInstance.reset(new Players);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    template <int N> const std::shared_ptr<birth::Level<N>>& level() const { return reinterpret_cast<const std::shared_ptr<birth::Level<N>>&>(mLevel); }
    char _0[0x498];
    std::shared_ptr<Object> mLevel;                                 // 0x498
    char _4a8[0x218];
    static std::unique_ptr<Players, void (*)(Players*)> sInstance;       // 0x1c97188
};
namespace birth {
template <int N> struct Mother : Object {                                         // an actor that asks for others
    const Vector3f& position() const { if (!mBody) return Body::sNowhere.mAt; return mBody->position(); }
    const Spot& spot() const { if (!mBody) return Body::sNowhere; return mBody->spot(); }
    char _44[4];
    std::weak_ptr<Level<N>> mLevel;                                 // 0x048
    char _58[0x28];
    Body* mBody;                                                    // 0x080
    char _88[0x18];
    unsigned short mKind;                                           // 0x0a0
    char _a2[6];
    unsigned mId;                                                   // 0x0a8
    char _ac[4];
    int mNumber;                                                    // 0x0b0
    char _b4[8];
    Option mOptions[8];                                             // 0x0bc: what the actor was made with
    char _fc[0x34];
    std::shared_ptr<Given<N>> mGiven[2];                            // 0x130
    char _150[0x100];
    struct Done* mDone;                                             // 0x250
    char _258[8];
    Spot mSpot;                                                     // 0x260
};
}
