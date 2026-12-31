// build: lto
// Five flags that are switched on when the name that belongs to them was seen (a loop that the compiler wrote out). Names are guesses.
#include <memory>

namespace per {
struct HasFlags { char _0[0x40]; unsigned mFlags; char _44[0x23c]; };
struct FlagOwner : HasFlags { void setFlag(unsigned which, bool on); };                         // 0xc54f30
inline bool isAlive(std::shared_ptr<HasFlags> p) { return p && !(p->mFlags & 0x40000000); }
struct Name { const char* mText; unsigned long mSize; };
struct NameOwner : HasFlags {};
struct NameAt : Name { NameAt(NameOwner* owner, unsigned long which); };                      // 0xa332a0
struct Seen { bool has(const Name& name) const; };                                         // 0xdfa920
extern Seen gSeen;                                                                         // 0x1cc1120
struct FlaggedOf { std::shared_ptr<FlagOwner> mObject; FlaggedOf(NameOwner* owner); };           // 0xa331b0
struct WatchState { char _0[0x58]; bool mDone; };                                           // 0x58
struct NameWatch {
    std::shared_ptr<NameOwner> mOwner;                                                       // 0x00
    WatchState* mState;                                                                      // 0x10
    __attribute__((used)) void update();
};
}
// family 0x0a32f50 _ZN3per9NameWatch6updateEv
void per::NameWatch::update() {
    if (isAlive(mOwner)) {
        FlaggedOf to(mOwner.get());
        if (isAlive(to.mObject)) {
            for (int i = 0; i < 5; ++i) {
                if (gSeen.has(NameAt(mOwner.get(), i))) to.mObject->setFlag(i, true);
            }
        }
    }
    mState->mDone = true;
}
