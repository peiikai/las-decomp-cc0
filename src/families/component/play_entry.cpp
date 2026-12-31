// Starts an entry of a table (known by its number) with a callback. The names are guesses.
// build: lto
#include "actor/std.h"
#include "actor/Factory.h"

namespace per {
struct Entry {                          // 0x40 bytes
    const char* mName;                  // 0x00
    unsigned mNameLength;               // 0x08
    int mId;                            // 0x10
    char _[0x28];
};
struct Table { char _0[0x70]; };
struct TableFile {                      // 0x1cab410
    TableFile() : mTable(), mFile() {}
    ~TableFile();                       // 0x089a300
    std::shared_ptr<Table> mTable;      // 0x00
    std::shared_ptr<char> mFile;        // 0x10
};
struct EntryRef {
    std::shared_ptr<Table> mTable;      // 0x00, keeps the entry alive
    const Entry* mEntry = nullptr;      // 0x10
};
inline TableFile& tableFile() { static TableFile sFile; return sFile; }
void find(EntryRef* out, int id);
__attribute__((noinline)) EntryRef findEntry(TableFile&, int id) {        // 0x089d6e0, body not written yet
    EntryRef ref;
    find(&ref, id);
    return ref;
}

struct PlayEvent;
typedef std::function<void(PlayEvent*)> Callback;
extern Callback sDefaultCallback;       // 0x1cad2f0
struct PlayOptions {
    PlayOptions();                      // 0x0899d10
    void setOnEnd(Callback f) { mOnEnd = f; }
    std::function<void(const Entry*)> mFirst;   // 0x00, some other type: it is on the heap more often than the others
    Callback mOnEnd;                    // 0x30
    Callback mThird;                    // 0x60
};
// A name that may be missing.
struct MaybeName : Name { MaybeName(const char* s, size_t length) : Name(s, length) { if (!s) mLength = 0; } };
struct Class { char _[8]; };
void play(Class* self, const PlayOptions& options, const Name& name);     // 0x089b960

// family 0x016f650 _ZN3per9playEntryEPNS_5ClassEiRKNSt3__18functionIFvPNS_9PlayEventEEEE
__attribute__((used)) bool playEntry(Class* self, int id, const Callback& onEnd) {
    EntryRef ref = findEntry(tableFile(), id);
    const Entry* entry = ref.mEntry;
    if (!entry) return false;
    PlayOptions options;
    if (onEnd) options.setOnEnd(onEnd);
    else options.setOnEnd(sDefaultCallback);
    play(self, options, MaybeName(entry->mName, entry->mNameLength));
    return true;
}
}
