// build: lto
// Small functions of places (actor/Birth.h) that had a file of their own: they were taken into their callers only when the game was linked.
#include "actor/Birth.h"

namespace birth {
void Spot::move(const Vector3f& by) noexcept { mAt.mValue = mAt.mValue + by.mValue; }
struct Body19 : Object {};
struct Child19 : Object { char _44[0x3c]; std::shared_ptr<Body19> mBody; };
void follow19(Body19* body, const void* owner, int what, const unsigned char& how);       // 0x0fb83f0
void letFollow(const Child19* child, const void* owner) {
    auto body = child->mBody;
    if (body) follow19(body.get(), owner, 0, 7);
}
struct Mother24;
struct Child24 : Object {
    void setMother(const std::weak_ptr<Mother24>& mother) noexcept;
    char _44[0x464];
    std::weak_ptr<Mother24> mMother;                                // 0x4a8
};
void Child24::setMother(const std::weak_ptr<Mother24>& mother) noexcept { mMother = mother; }
}
