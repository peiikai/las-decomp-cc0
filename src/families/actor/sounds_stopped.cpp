// Sounds that are switched off by group. The game has it in a file of its own: it was put into its callers only at link time.
// level: O3
#include <unordered_map>
#include <vector>
#define V(n) virtual void v##n();
namespace birth {
struct Player77 { V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    virtual void stop(int voice, int time); };                      // 0xa0
struct Voices77 { std::vector<short> mIds; bool mIsOn; };
struct Sounds77 {
    void stop(int group) {
        auto found = mGroups.find(group);
        if (found == mGroups.end()) return;
        found->second.mIsOn = false;
        for (short id : found->second.mIds) if (id != -1) mPlayer->stop(id, 0);
    }
    void* _0;
    Player77* mPlayer;                                              // 0x08
    char _10[8];
    std::unordered_map<int, Voices77> mGroups;                      // 0x18
};
struct SoundPart77 { void stop(int group) noexcept; char _0[0x10]; Sounds77* mSounds; };
__attribute__((always_inline)) void SoundPart77::stop(int group) noexcept { mSounds->stop(group); }
}
