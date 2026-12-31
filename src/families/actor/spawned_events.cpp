// Starts something that runs a script (a talk, an event) and lets the object handle some of the script's commands itself. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"

namespace per { struct Starter; struct EarlyStarter; struct SharedStarter; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Starter>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // 0x098bd10
}}
#include "lib/actor.h"
#include "lib/states.h"
#include "actor/Factory.h"
template <> __attribute__((noinline)) std::shared_ptr<per::Starter> sharedFrom(const std::weak_ptr<Object>& p);                             // 0x098d300
template <> __attribute__((noinline)) std::shared_ptr<per::EarlyStarter> sharedFrom(const std::weak_ptr<Object>& p);                        // 0x0a15820
template <> __attribute__((noinline)) std::shared_ptr<per::SharedStarter> sharedFrom(const std::weak_ptr<Object>& p);                       // 0x09c81d0

struct Script;
struct ScriptRunner : Object {
    // A handler gets the command's name and says whether it was one of its own.
    void setCommands(std::function<bool(Script&, const Name&)> commands) { mCommands = commands; }
    char _44[0x3bc];
    std::function<bool(Script&, const Name&)> mCommands;                                    // 0x400
};
struct StarterBase : Object {
    // 0x094f220. The real body is long and not written yet; this one only tells the compiler what kind of function it calls.
    __attribute__((noinline)) std::shared_ptr<ScriptRunner> start(const Name& name) { return std::shared_ptr<ScriptRunner>(newRunner(name)); }
    ScriptRunner* newRunner(const Name& name);
};

__attribute__((used)) std::shared_ptr<ScriptRunner> (StarterBase::*gStart)(const Name&) = &StarterBase::start;       // scripts call it through a table (guess)

namespace per {
struct Starter : StarterBase {
    __attribute__((used)) std::shared_ptr<ScriptRunner> startOwn(const Name& name) {
        std::shared_ptr<Starter> self = sharedFrom<Starter>(weak_from());
        std::shared_ptr<ScriptRunner> runner = start(name);
        if (isAlive(runner)) {
            runner->setCommands([self](Script& script, const Name& command) { return handle(self, script, command); });
            return runner;
        }
        return {};
    }
    static bool handle(const std::shared_ptr<Starter>& self, Script& script, const Name& command);     // the commands of this class
};
// The same, written with an early return.
struct EarlyStarter : StarterBase {
    __attribute__((used)) std::shared_ptr<ScriptRunner> startOwn(const Name& name) {
        std::shared_ptr<EarlyStarter> self = sharedFrom<EarlyStarter>(weak_from());
        std::shared_ptr<ScriptRunner> runner = start(name);
        if (!isAlive(runner)) return {};
        runner->setCommands([self](Script& script, const Name& command) { return handle(self, script, command); });
        return runner;
    }
    static bool handle(const std::shared_ptr<EarlyStarter>& self, Script& script, const Name& command);
};
// Like Starter, but its shared_ptr has no destructor of its own.
struct SharedStarter : StarterBase {
    __attribute__((used)) std::shared_ptr<ScriptRunner> startOwn(const Name& name) {
        std::shared_ptr<SharedStarter> self = sharedFrom<SharedStarter>(weak_from());
        std::shared_ptr<ScriptRunner> runner = start(name);
        if (isAlive(runner)) {
            runner->setCommands([self](Script& script, const Name& command) { return handle(self, script, command); });
            return runner;
        }
        return {};
    }
    static bool handle(const std::shared_ptr<SharedStarter>& self, Script& script, const Name& command);
};
// These keep a plain pointer to themselves.
struct PlainStarter : StarterBase {
    __attribute__((used)) std::shared_ptr<ScriptRunner> startOwn(const Name& name) {
        std::shared_ptr<ScriptRunner> runner = start(name);
        if (isAlive(runner)) runner->setCommands([this](Script& script, const Name& command) { return handle(script, command); });
        return runner;
    }
    bool handle(Script& script, const Name& command);
};
struct PlainCheckedStarter : StarterBase {
    __attribute__((used)) std::shared_ptr<ScriptRunner> startOwn(const Name& name) {
        std::shared_ptr<ScriptRunner> runner = start(name);
        if (isAlive(runner)) {
            runner->setCommands([this](Script& script, const Name& command) { return handle(script, command); });
            return runner;
        }
        return {};
    }
    bool handle(Script& script, const Name& command);
};
__attribute__((used)) std::shared_ptr<SharedStarter> sharedAgain(SharedStarter& s) { return sharedFrom<SharedStarter>(s.weak_from()); }
__attribute__((used)) std::shared_ptr<EarlyStarter> sharedAgain(EarlyStarter& s) { return sharedFrom<EarlyStarter>(s.weak_from()); }
__attribute__((used)) std::shared_ptr<Starter> sharedAgain(Starter& s) { return sharedFrom<Starter>(s.weak_from()); }       // some other caller
}
template <> __attribute__((noinline)) std::shared_ptr<per::Starter> sharedFrom(const std::weak_ptr<Object>& p) {
    return dynamicPointerCast<per::Starter>(std::shared_ptr<Object>(p));
}
template <> __attribute__((noinline)) std::shared_ptr<per::EarlyStarter> sharedFrom(const std::weak_ptr<Object>& p) {
    return dynamicPointerCast<per::EarlyStarter>(std::shared_ptr<Object>(p));
}
template <> __attribute__((noinline)) std::shared_ptr<per::SharedStarter> sharedFrom(const std::weak_ptr<Object>& p) {
    return dynamicPointerCast<per::SharedStarter>(std::shared_ptr<Object>(p));
}
// family 0x098cbc0 _ZN3per7Starter8startOwnERK4Name
// family 0x0a14ec0 _ZN3per12EarlyStarter8startOwnERK4Name
// family 0x09c7d60 _ZN3per13SharedStarter8startOwnERK4Name
// family 0x093b130 _ZN3per12PlainStarter8startOwnERK4Name
// family 0x0a576a0 _ZN3per19PlainCheckedStarter8startOwnERK4Name
