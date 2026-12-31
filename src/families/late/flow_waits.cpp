// Runs an event file and goes on when it has ended. Names are guesses; the classes are those of families/actor/enemy_start.cpp.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "ui/After.h"
#include "actor/Ui.h"
#define USED __attribute__((used))
#define KEPT __attribute__((noinline))

namespace flow {
// A vector of pointers. Its destructor stayed a function here, which the library's class cannot be told.
struct Ended {};
typedef After<Ended> AfterEnded;
struct Data; struct Request;                                         // a loaded file and one that is still being read
struct Handle { std::shared_ptr<Data> mData; std::shared_ptr<Request> mRequest; };
struct Loader {                                                     // ResourceLoader once more, with run counts of its own
    Loader();                                                       // 0x0fb9660
    static Loader* instance() {
        if (!sInstance) sInstance = new Loader;
        return sInstance;
    }
    void find(NOESCAPE Handle* out, const Name& path);
    MAKER Handle request(const Name& path) { Handle handle; find(&handle, path); return handle; }     // 0x0fbbe50
    char _0[0x4b8];
    static Loader* sInstance;                                       // 0x1cc6db8
};
struct Report;
struct Manager {                                                    // PlayerManager once more
    Manager();                                                      // 0x0007370
    static void destroy(Manager* p);                                // 0x001bcf0
    static Manager& instance() {
        if (!sInstance) {
            sInstance.reset(new Manager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x5d8];
    Report* mReport;                                                // 0x5d8
    char _5e0[0x6c0 - 0x5e0];
    static std::unique_ptr<Manager, void (*)(Manager*)> sInstance;  // 0x1c97188
};
struct Objects {
    ~Objects();                                                     // 0x00795f0
    std::shared_ptr<Object>* mBegin = nullptr; std::shared_ptr<Object>* mEnd = nullptr; std::shared_ptr<Object>* mCapacity = nullptr;
};
int collectPlayers(Objects* out);      // 0x002c670, guess: gives back how many it found
struct Talker;
struct File;                                                        // an event file that is there
void prepare(Data* file);                                     // 0x003dc20
void fileOf(NOESCAPE std::shared_ptr<File>* out, const Handle& handle);
MAKER std::shared_ptr<File> fileOf(const Handle& handle) { std::shared_ptr<File> made; fileOf(&made, handle); return made; }          // 0x003d9f0
void talkerOf(NOESCAPE std::shared_ptr<Talker>* out, Object* object);
MAKER std::shared_ptr<Talker> talkerOf(Object* object) { std::shared_ptr<Talker> made; talkerOf(&made, object); return made; }               // 0x00fd850
struct Flow {                                                       // a running flow of the file
    void load();                                                    // 0x080db00
    KEPT void add(const std::shared_ptr<Talker>& actor) { addCopy(actor); }        // 0x080f7d0
    void addCopy(std::shared_ptr<Talker> actor);
};
void flowInto(NOESCAPE std::shared_ptr<Flow>* out, const std::shared_ptr<File>& file, const Name& entry);
MAKER std::shared_ptr<Flow> makeFlow(const std::shared_ptr<File>& file, const Name& entry) { std::shared_ptr<Flow> made; flowInto(&made, file, entry); return made; }        // 0x080c290
USED void addOther(Flow* flow, const std::shared_ptr<Talker>& t) { flow->add(t); }       // not in the game
struct Playing1 { virtual ~Playing1(); };
struct Playing2 { virtual ~Playing2(); };
struct Playing : virtual Playing1, virtual Playing2, virtual AfterEnded::Ending {};                                 // a flow that is played
struct Flows {                                                      // the same object as SoundManager, 0x1e0 bytes
    Flows();                                                        // 0x081c100
    static void destroy(Flows* p);                                  // 0x081c430
    static Flows* instance() {
        if (!sInstance) {
            sInstance.reset(new Flows);
            sInstance.get_deleter() = destroy;
        }
        return sInstance.get();
    }
    void playInto(NOESCAPE std::shared_ptr<Playing>* out, const std::shared_ptr<Flow>& flow, const Name& name);
    MAKER std::shared_ptr<Playing> play(const std::shared_ptr<Flow>& flow, const Name& name) { std::shared_ptr<Playing> made; playInto(&made, flow, name); return made; }       // 0x081f310
    char _0[0x1e0];
    static std::unique_ptr<Flows, void (*)(Flows*)> sInstance;      // 0x1cb24d8
};
void reportStart(Report* report, unsigned char kind);               // 0x0df46a0, guess: play statistics

struct Rapids { char _0[0x18]; unsigned char mState; void started(); };                                // the river ride
struct RapidsStart {
    virtual ~RapidsStart();
    Rapids* mRapids;                                                // 0x08
    void operator()();
};
// family 0x0df1480 _ZN4flow11RapidsStartclEv
USED void RapidsStart::operator()() {
    Rapids* rapids = mRapids;
    if (rapids->mState == 1) {                                      // not "!= 1 return": the last landing pad has its own _Unwind_Resume
        Handle handle = Loader::instance()->request(Name("event/Common.bfevfl", 0x13));
        if (handle.mData) prepare(handle.mData.get());
        std::shared_ptr<File> file = fileOf(handle);
        if (!file) return;
        std::shared_ptr<Flow> flow = makeFlow(file, Name("StartRapidFlow", 14));
        if (!flow) return;
        Flow* running = flow.get();
        running->load();
        Objects players;
        if (collectPlayers(&players) > 0) running->add(talkerOf(players.mBegin[0].get()));
        std::shared_ptr<Playing> playing = Flows::instance()->play(flow, Name(nullptr, 0));
        AfterEnded::end(playing, [rapids](Ended) { rapids->started(); });
        reportStart(Manager::instance().mReport, 2);
    }
}
}
