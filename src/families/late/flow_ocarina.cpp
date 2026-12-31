// A song is played on the ocarina: runs its event with everything in the field that takes part. Names are guesses.
// build: lto ../lib/types.cpp
#include <string.h>
#include <vector>
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/FlowRun.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace run {
struct Base45a { virtual ~Base45a(); }; struct Base45b { virtual ~Base45b(); };
struct Data45 : virtual Base45a, virtual Base45b {};
struct Request45 : virtual Data45 {};
struct Handle45 { std::shared_ptr<Data45> mData; std::shared_ptr<Request45> mRequest; };
struct Loader45 {                                                   // ResourceLoader
    Loader45();                                                     // 0x0fb9660
    static Loader45* instance() {
        if (!sInstance) sInstance = new Loader45;
        return sInstance;
    }
    void find(NOESCAPE Handle45* out, const Name& path);
    MAKER Handle45 request(const Name& path) { Handle45 handle; find(&handle, path); return handle; }      // 0x0fbbe50
    char _0[0x4b8];
    static Loader45* sInstance;                                     // 0x1cc6db8
};
struct Entry45 {                                                    // FixedString<0x20>
    Entry45() : mText(), mLength(0) {}
    Name name() const { return Name(mText, mLength); }
    void clear() { mText[0] = 0; mLength = 0; }
    char mText[0x20];
    size_t mLength;
};
struct Texts45;
struct Text45 {                                                     // a name that may come from a plain string
    Text45(const char* data, size_t length) : mData(data), mLength(length) {}
    Text45(const char* data) : mData(data), mLength(data ? strlen(data) : 0) {}
    const char* mData; size_t mLength;
};
void find45(Entry45* out, Texts45* texts, const Text45& name);      // 0x0dd7500
template <> struct File<45> { char _0[0x60]; Texts45* mTexts; };
inline void findIn45(Entry45& out, const std::shared_ptr<File<45>>& file, const Text45& name) { find45(&out, file->mTexts, name); }
void fileInto45(NOESCAPE std::shared_ptr<File<45>>* out, const Handle45& handle);
MAKER std::shared_ptr<File<45>> fileOf45(const Handle45& handle) { std::shared_ptr<File<45>> made; fileInto45(&made, handle); return made; }            // 0x003d9f0
struct Node45; struct Part45;
struct Group45 {                                                    // guess: those who listen
    Node45*& at(size_t i);                                          // 0x0022780
    size_t size() const { return mNodes.size(); }
    char _0[0x100];
    std::vector<Node45*> mNodes;                                    // 0x100
};
void partInto45(NOESCAPE std::shared_ptr<Part45>* out, Node45* node);
MAKER std::shared_ptr<Part45> partOf45(Node45* node) { std::shared_ptr<Part45> made; partInto45(&made, node); return made; }                       // 0x002ebe0
template <> struct Talker<45> { char _0[0x43]; unsigned char mFlags; };
void talkerInto45(NOESCAPE std::shared_ptr<Talker<45>>* out, Part45* part);
MAKER std::shared_ptr<Talker<45>> talkerOf45(Part45* part) { std::shared_ptr<Talker<45>> made; talkerInto45(&made, part); return made; }          // 0x00fd850
struct Signal45 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void emit(unsigned char song); };
struct Field45 {
    char _0[0x1bc0];
    Signal45 mSong;                                                 // 0x1bc0
    char _1bc8[0x1ef8 - 0x1bc8];
    Entry45 mEntry;                                                 // 0x1ef8
    std::weak_ptr<Group45> mGroup;                                  // 0x1f20
};
struct Save45 { char _0[0xa1]; unsigned char mSong; };
extern Save45* gSave45;                                             // 0x1cc1368
extern const char* const gSongs45[];                                // 0x1c1e138
struct Ocarina45 {
    void play(Field45& field) noexcept;
    char _0[0x30];
    std::shared_ptr<Playing<45>> mPlaying;                          // 0x30
};
struct Then45 { Ocarina45* mOcarina; size_t mSong; void operator()(Tag<45>) const; };
// family 0x0dd6b00 _ZN3run9Ocarina454playERNS_7Field45E
USED void Ocarina45::play(Field45& field) noexcept {
    unsigned char song = gSave45->mSong;
    Signal45& signal = field.mSong; signal.emit(song);
    Handle45 handle = Loader45::instance()->request(Name("event/Common.bfevfl", 19));
    std::shared_ptr<File<45>> file = fileOf45(handle);
    Entry45 entry;
    std::shared_ptr<Group45> group;
    if (field.mEntry.mLength) {
        findIn45(entry, file, Text45(field.mEntry.mText, field.mEntry.mLength));
        group = field.mGroup.lock();
        field.mEntry.clear();
        field.mGroup.reset();
    } else {
        findIn45(entry, file, Text45(gSongs45[song]));
    }
    std::shared_ptr<Flow<45>> flow = makeFlow<45>(file, entry.name());
    mPlaying = nullptr;
    if (flow) {
    flow->load();
    if (group) {
        for (size_t i = 0; group->size() > i; ++i) {
            std::shared_ptr<Talker<45>> talker = talkerOf45(partOf45(group->at(i)).get());
            if (isGood(talker)) flow->add(talker);
        }
    }
    mPlaying = Flows<45>::instance().play(flow);
    After<Tag<45>>::end(mPlaying, Then45{this, song});
    }
}
USED void useOcarina45(Loader45* l, const Handle45& h, Node45* n, Part45* p, const std::shared_ptr<File<45>>& f, const Name& name, Flows<45>& flows, const std::shared_ptr<Flow<45>>& flow, const std::shared_ptr<Talker<45>>& t) {
    l->request(name); fileOf45(h); partOf45(n); talkerOf45(p); makeFlow<45>(f, name); flows.play(flow); flow->add(t);
}
}
