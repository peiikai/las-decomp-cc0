// build: lto
// The end of a user interface part that shares four things. The class is not known, all names are guesses.
#include "actor/std.h"

namespace per {
struct UiPart {
    virtual ~UiPart();                           // 0x0e5ada0
    char _8[0x88];
};
struct Shared { virtual ~Shared(); };
struct SharedItem { std::shared_ptr<Shared> mItem; void* mWhat; };

struct FourItems : UiPart {
    __attribute__((used)) ~FourItems() override;
    SharedItem mFirst, mSecond, mThird, mFourth; // 0x90, 0xa8, 0xc0, 0xd8
};
FourItems::~FourItems() {}
}
// family 0x0e5b670 _ZN3per9FourItemsD2Ev
