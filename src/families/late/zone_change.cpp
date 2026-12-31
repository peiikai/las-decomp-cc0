// Changes the zone of the level: waits for it, for the sound that plays now, and then goes on. Names are guesses.
// build: lto ../lib/types.cpp
#include <deque>
#include "actor/std.h"
#include "actor/Factory.h"
#include "actor/PlayerManager.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace zones {
struct Tag {};
typedef After<Tag>::Ending Ending;
typedef After<Tag>::Next Next;
struct ToneBase1 { virtual ~ToneBase1(); }; struct ToneBase2 { virtual ~ToneBase2(); };
struct Tone : virtual ToneBase1, virtual ToneBase2, virtual Ending {};
struct Tones {                                                      // SoundManager with run counts of its own
    Tones();                                                        // 0x081c100
    static void destroy(Tones* p);                                  // 0x081c430
    static Tones& instance() {
        if (!sInstance) {
            sInstance.reset(new Tones);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    std::shared_ptr<Tone> current() const {
        if (mPlaying.empty()) return {};
        return mPlaying.front();
    }
    char _0[0x1a8];
    std::deque<std::shared_ptr<Tone>> mPlaying;                     // 0x1a8
    char _1d8[8];
    static std::unique_ptr<Tones, void (*)(Tones*)> sInstance;      // 0x1cb24d8
};
struct Params { Params(const Params& o) : mData(o.mData) {} ~Params() {} void* mData; };                                     // guess: what a flow hands to a step
int getInt(const Params& p, const Name& name);                      // 0x109f860
struct Level;
struct Place;                                                       // guess: holds the zones
void placeInto(NOESCAPE std::shared_ptr<Place>* out, Level* level);
MAKER std::shared_ptr<Place> placeOf(Level* level) { std::shared_ptr<Place> made; placeInto(&made, level); return made; }                   // 0x001b730
void changeInto(NOESCAPE std::shared_ptr<Ending>* out, Place* place, int zone);
MAKER std::shared_ptr<Ending> change(Place* place, int zone) { std::shared_ptr<Ending> made; changeInto(&made, place, zone); return made; }      // 0x08661e0
struct Players {                                                    // PlayerManager with run counts of its own
    Players();                                                      // 0x0007370
    static void destroy(Players* p);                                // 0x001bcf0
    static Players& instance() {
        if (!sInstance) {
            sInstance.reset(new Players);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x4a8];
    Level* mLevel;                                                  // 0x4a8, guess
    char _4b0[0x6c0 - 0x4b0];
    static std::unique_ptr<Players, void (*)(Players*)> sInstance;  // 0x1c97188
};
struct Task;                                                        // what is still to be done
void taskInto(NOESCAPE std::shared_ptr<Task>* out, const std::shared_ptr<Ending>& w, const Next& f);
MAKER std::shared_ptr<Task> whenOver(const std::shared_ptr<Ending>& w, const Next& f) { std::shared_ptr<Task> made; taskInto(&made, w, f); return made; }            // 0x07e57a0
struct Started { int mZone; void operator()(Tag) const; };
struct Quiet { int mZone; void operator()(Tag) const; };
struct Last { void operator()(Tag) const; };
// family 0x07ffc50 _ZN5zones10changeZoneERKNS_6ParamsE
__attribute__((noinline)) std::shared_ptr<Task> changeZone(const Params& params) {
    int zone = getInt(Params(params), Name("zoneID", 6));
    std::shared_ptr<Place> place = placeOf(Players::instance().mLevel);
    if (!place) return nullptr;
    std::shared_ptr<Ending> changed = change(place.get(), zone);
    if (!changed) return nullptr;
    After<Tag>::endOf(changed, Started{zone});
    After<Tag>::end(Tones::instance().current(), Quiet{zone});
    return whenOver(changed, Last());
}
USED void useChange(const Params& q, Level* l, Place* p, const std::shared_ptr<Ending>& w, const Next& f) { changeZone(q); changeZone(q); placeOf(l); change(p, 1); whenOver(w, f); }
}
