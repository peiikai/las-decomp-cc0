// An object that falls apart into two smaller ones, see births.cpp. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp births_place.cpp
#include "actor/Birth.h"
#include "actor/Angles.h"
#define USED __attribute__((used))
namespace birth {
Vector3f clearOfWalls72(const Vector3f& at, const Vector3f& from) noexcept;  // 0x079c450: guess, the place nearest to `at` that can be seen from `from`
inline Vector3f turned72(const Quaternion& turn, const Vector3f& v) { Vector3f r; r.mValue = rotate(turn.mValue, v.mValue); return r; }
void placeAt72(Birth<72>& birth, NOESCAPE const Spot& there);
struct Mover72 { void moveTo(const Vector3f& at); };                // 0x0fb6e00
struct Child72 : Object { char _44[0x3c]; Mover72* mBody; };        // 0x080
struct Me72 : Object {};
void selfInto72(NOESCAPE std::shared_ptr<Me72>* out, Object* self, void* count);
MAKER std::shared_ptr<Me72> selfOf72(Object* self, void* count) { std::shared_ptr<Me72> made; selfInto72(&made, self, count); return made; }       // 0x079c840
void swapLater72(Object* level, const std::shared_ptr<Object>& self, const std::shared_ptr<Object>& with);
MAKER void replace72(Object* level, std::shared_ptr<Object> self, std::shared_ptr<Object> with) {                       // 0x002dcc0
    if (level && self && with) swapLater72(level, std::shared_ptr<Object>(self), std::shared_ptr<Object>(with));
}
struct Mother72 : Mother<72> {
    USED void split();
    char _290[0x15f2 - 0x290];
    unsigned char mColor;                                           // 0x15f2: guess
};
// family 0x079b980 _ZN5birth8Mother725splitEv
void Mother72::split() {
    Birth<72> birth(0x1d, mNumber);
    birth.mOptions.mAt[0] = 1;
    birth.mOptions.mAt[1] = int(mColor);
    birth.mLinks.at<72>(0) = mGiven[0];
    static const Vector3f cOffsets[] = {{-0.5f, 0, 0}, {0.5f, 0, 0}};
    for (const Vector3f& offset : cOffsets) {
        Vector3f at = spot().mAt + turned72(spot().mTurn, offset);
        at = clearOfWalls72(at, spot().mAt);
        const Quaternion& turn = spot().mTurn;
        placeAt72(birth, Spot{at, turn, Vector3f::ConstantOne});
        auto child = bear(mLevel.lock(), birth);
        if (child) {
            if (Mover72* body = reinterpret_cast<Child72*>(child.get())->mBody) body->moveTo(at);
            const Self& me = reinterpret_cast<const Self&>(weak_from());
            replace72(mLevel.lock().get(), std::move(std::shared_ptr<Object>(selfOf72(me.object, me.count))), child);
        }
    }
}
}
