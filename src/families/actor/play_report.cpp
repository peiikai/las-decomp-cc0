// What every play report starts with. Each kind of report has its own copy of the function. The report's texts and the names of
// nn are from the game, the other names are guesses.
// build: lto
#include "actor/std.h"
#include "actor/Ui.h"

namespace nn {
namespace util { int TSNPrintf(char* out, size_t size, const char* format, ...); }
namespace prepo {
struct PlayReport {
    unsigned Add(const char* key, const char* value);
    unsigned Add(const char* key, long value);
};
}}

struct SaveId {
    void* _0;
    unsigned char mBytes[16];                    // 0x08
};
struct PlayTime { char _0[0x20]; long mTotal; };
struct Progress { char _0[0x9a]; unsigned char mTrade; };       // 0x9a: how far the chain of trades is ("Warashibe")

// The loaded save data; gGameState of game/GameState.h (0x1cc1360) is the part from 0x260 on.
struct SaveGlobals {
    SaveId* mId;                                 // 0x000
    char _8[0x258];
    PlayTime* mTime;                             // 0x260
    Progress* mProgress;                         // 0x268
};
extern SaveGlobals gSave;                        // 0x1cc1100

// The table of chapters: each one has conditions, the last chapter whose conditions hold is the current one.
struct ChapterFile { char _0[0x70]; struct Header { char _0[0x28]; int mCount; }* mHeader; };
struct Chapters {
    static Chapters& instance() {
        UiManager::instance();
        if (!sInstance) sInstance = new Chapters();
        return *sInstance;
    }
    static bool isReached(unsigned index);       // 0x0f9d8d0
    unsigned current() const {
        unsigned chapter = 0xff;
        for (unsigned i = 0, n = mFile->mHeader->mCount; i < n; i++)
            if (isReached(i)) chapter = i;
        return chapter;
    }
    ChapterFile* mFile = nullptr;
    void* _8[5] = {};
    static Chapters* sInstance;                  // 0x1cc3ad0
};

namespace per {
struct Report {
    __attribute__((used)) void addCommon();
    char _0[0x10];
    nn::prepo::PlayReport mReport;               // 0x10
};

// family 0x0df3b30 _ZN3per6Report9addCommonEv
void Report::addCommon() {
    nn::prepo::PlayReport& report = mReport;
    char id[37];
    const unsigned char* b = gSave.mId->mBytes;
    nn::util::TSNPrintf(id, sizeof(id), "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
                        b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
    report.Add("SaveId", id);
    report.Add("TotalTimePlayed", gSave.mTime->mTotal);
    report.Add("Chapter", long(Chapters::instance().current()));
    report.Add("Warashibe", long(gSave.mProgress->mTrade));
}
}
