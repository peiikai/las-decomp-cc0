// Runs an event file, for callers with run counts of their own (N). The classes are those of src/families/actor/enemy_start.cpp, names are guesses.
#pragma once
#include "ui/After.h"
namespace run {
template <int N> struct Tag {};
template <int N> struct File;                                       // an event file that is there
template <int N> struct Talker {                                    // somebody who takes part
    virtual ~Talker();
};
struct FlowBase {                                                   // a running flow of the file
    void load();                                                    // 0x080db00
    void setUp();                                                   // 0x080ebb0, guess
    bool isLate();                                                  // 0x080ed90, guess
    void skip();                                                    // 0x080f160, guess
};
template <int N> struct Flow : FlowBase {
    __attribute__((noinline)) void add(const std::shared_ptr<Talker<N>>& actor) { addCopy(actor); }        // 0x080f7d0
    void addCopy(std::shared_ptr<Talker<N>> actor);
};
template <int N> void flowInto(NOESCAPE std::shared_ptr<Flow<N>>* out, NOESCAPE const std::shared_ptr<File<N>>& file, const Name& entry);
template <int N> MAKER std::shared_ptr<Flow<N>> makeFlow(NOESCAPE const std::shared_ptr<File<N>>& file, const Name& entry) { std::shared_ptr<Flow<N>> made; flowInto(&made, file, entry); return made; }     // 0x080c290
struct Playing1 { virtual ~Playing1(); }; struct Playing2 { virtual ~Playing2(); };
template <int N> struct Playing : virtual Playing1, virtual Playing2, virtual After<Tag<N>>::Ending {};              // a flow that is played
template <int N> struct Flows {                                     // the same object as SoundManager, 0x1e0 bytes
    Flows();                                                        // 0x081c100
    static void destroy(Flows* p);                                  // 0x081c430
    static Flows& instance() {
        if (!sInstance) {
            sInstance.reset(new Flows);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    void playInto(NOESCAPE std::shared_ptr<Playing<N>>* out, const std::shared_ptr<Flow<N>>& flow);
    void playInto(NOESCAPE std::shared_ptr<Playing<N>>* out, const std::shared_ptr<Flow<N>>& flow, const Name& name);
    MAKER std::shared_ptr<Playing<N>> play(const std::shared_ptr<Flow<N>>& flow) { std::shared_ptr<Playing<N>> made; playInto(&made, flow); return made; }         // 0x081f2e0
    MAKER std::shared_ptr<Playing<N>> play(const std::shared_ptr<Flow<N>>& flow, const Name& name) { std::shared_ptr<Playing<N>> made; playInto(&made, flow, name); return made; }                 // 0x081f310
    template <class P> void playWithInto(NOESCAPE std::shared_ptr<Playing<N>>* out, const std::shared_ptr<Flow<N>>& flow, const std::shared_ptr<P>& values);
    template <class P> MAKER std::shared_ptr<Playing<N>> playWith(const std::shared_ptr<Flow<N>>& flow, const std::shared_ptr<P>& values) { std::shared_ptr<Playing<N>> made; playWithInto(&made, flow, values); return made; }       // 0x081f310, the source is in flow_play.cpp
    char _0[0x1e0];
    static std::unique_ptr<Flows, void (*)(Flows*)> sInstance;      // 0x1cb24d8
};
template <int N> struct Watched { char _0[0x43]; unsigned char mFlags; };          // guess
template <class T> inline bool isGood(std::shared_ptr<T> p) { return p && !(p->mFlags & 0x40); }
template <int N> struct Owner : virtual Object {};
template <int N> void ownerInto(NOESCAPE std::shared_ptr<Owner<N>>* out, Object* p, void* counts);
template <int N> MAKER std::shared_ptr<Owner<N>> ownerOf(Object* p, void* counts) { std::shared_ptr<Owner<N>> made; ownerInto(&made, p, counts); return made; }
}
