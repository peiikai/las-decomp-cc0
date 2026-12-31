// Starts the flow file of a boss event with everybody who takes part. Names are guesses.
// build: lto ../lib/types.cpp scope.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Event.h"
#include "lib/states.h"
#include "actor/Scope.h"

namespace per {
struct Player;
struct Flow {                                    // 0x190 bytes, a running flow file
    Flow(const EventFile& file, const std::shared_ptr<::Actor>& target);             // 0x080d620
    void load();                                 // 0x080db00
    // 0x080f7d0, body not written here. The compiler must see that it does not keep the address of the argument.
    __attribute__((noinline)) void add(const std::shared_ptr<Talker>& actor) { addCopy(actor); }
    void addCopy(std::shared_ptr<Talker> actor);
    char _0[0x180];
    void setMode(int mode) { mMode = mode; }
    char mMode;                                  // 0x180
    char _181[0xf];
};
// 0x080d580
__attribute__((noinline)) inline std::shared_ptr<Flow> makeFlow(const EventFile& file, const std::shared_ptr<::Actor>& target) {
    return std::shared_ptr<Flow>(new Flow(file, target));
}
struct Flows : SoundManager {                    // the same object (guess: it runs every kind of flow, sounds too)
    void playInto(std::shared_ptr<Player>* out, const std::shared_ptr<Flow>& flow, const std::shared_ptr<Flow>& parent);
    // 0x081f2e0
    __attribute__((noinline)) std::shared_ptr<Player> play(const std::shared_ptr<Flow>& flow) {
        std::shared_ptr<Player> made;
        playInto(&made, flow, nullptr);
        return made;
    }
};

// family 0x015dbe0 _ZN3per5Event5startERKNSt3__110shared_ptrI5ActorEEi
__attribute__((used)) bool Event::start(const std::shared_ptr<::Actor>& target, int mode) {
    if (!isActorAlive() || !hasFile()) return false;
    auto& flows = static_cast<Flows&>(SoundManager::instance());
    stopPlaying();
    mFlow = makeFlow(mFile, target);
    if (!mFlow) return false;
    Scope scope;
    mFlow->load();
    if (isOtherAlive()) mFlow->add(mTalker);
    if (!mOthers.empty()) {
        for (auto& entry : mOthers) {
            auto other = entry.second.lock();
            if (isAlive(other)) mFlow->add(other);
        }
    }
    mFlow->setMode(mode);
    mPlayer = flows.play(mFlow);
    return mPlayer != nullptr;
}
}
