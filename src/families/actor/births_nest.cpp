// Two questions of actor 68, in a file of their own as in the game: they are only put in at link time, see births_states.cpp.
#include "actor/Birth.h"
#include <vector>
namespace birth {
struct Mother68;
struct Child68 : Object { char _44[0x404]; std::weak_ptr<Mother68> mMother; };             // 0x448
struct Door68 { char _0[8]; bool mIsOpen; char _9[3]; };
struct Mother68 : Mother<68> {
    int alive();
    void bearOne();
    bool isOpen() const;
    char _290[0xd0];
    std::vector<Door68> mDoors;                                     // 0x360
    int mMostAlive;                                                 // 0x378
    int mShortest, mLongest;                                        // 0x37c
    char _384[4];
    std::vector<std::weak_ptr<Child68>> mChildren;                  // 0x388
    int mWait;                                                      // 0x3a0
};
int Mother68::alive() {
    int count = 0;
    for (auto it = mChildren.begin(); it != mChildren.end();) {
        if (it->lock()) { ++count; ++it; }
        else it = mChildren.erase(it);
    }
    return count;
}
bool Mother68::isOpen() const { bool isOpen = false; for (const auto& door : mDoors) { isOpen = isOpen || door.mIsOpen; if (door.mIsOpen) break; } return isOpen; }
}
