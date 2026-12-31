// Somebody talks, and does something of its own when that has ended. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/FlowRun.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace run {
struct Speaker27 {
    std::shared_ptr<Playing<27>> talk(const Name& name, const Name& how);                 // 0x094a510
    void* _0;
    Object* mOwner;                                                 // 0x08
    void* mOwnerCounts;                                             // 0x10
};
struct Talker27 : Speaker27 { std::shared_ptr<Playing<27>> talk(const Name& name, const Name& how); };
struct Then27 { std::shared_ptr<Owner<27>> mOwner; void operator()(Tag<27>) const; };
// family 0x09b8f40 _ZN3run8Talker274talkERK4NameS3_
USED std::shared_ptr<Playing<27>> Talker27::talk(const Name& name, const Name& how) {
    std::shared_ptr<Owner<27>> owner = ownerOf<27>(mOwner, mOwnerCounts);
    std::shared_ptr<Playing<27>> playing = Speaker27::talk(name, how);
    if (!playing) return nullptr;
    After<Tag<27>>::end(playing, Then27{owner});
    return playing;
}
}
