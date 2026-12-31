// The files that the whole game needs are there: gives each sheet to those who use it, starts the rest and goes on when all is ready. Names are guesses.
// build: lto ../lib/types.cpp
#include <arm_neon.h>
#include <string.h>
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace sheets { template <int N> struct Tag {}; }
// ---- one number for each function
namespace sheets {
typedef After<Tag<58>>::Ending Ending58;
struct Sheet58; struct Ambience58; struct Files58; struct Sound58;
void sheetInto58(NOESCAPE std::shared_ptr<Sheet58>* out, Files58* files, NOESCAPE const Name& name);
MAKER std::shared_ptr<Sheet58> sheetOf58(Files58* files, const Name& name) { std::shared_ptr<Sheet58> made; sheetInto58(&made, files, name); return made; }        // 0x083a1e0
void ambienceInto58(NOESCAPE std::shared_ptr<Ambience58>* out, Files58* files, NOESCAPE const Name& name);
MAKER std::shared_ptr<Ambience58> ambienceOf58(Files58* files, const Name& name) { std::shared_ptr<Ambience58> made; ambienceInto58(&made, files, name); return made; }     // 0x083a230
struct Animations58 {
    static Animations58& instance() {
        if (!sInstance) sInstance.reset(new Animations58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a) noexcept;          // 0x0d6a360
    std::shared_ptr<Sheet58> mSheets[1];
    static std::unique_ptr<Animations58> sInstance;                  // 0x1cbaf70
};
struct Faces58 {
    static Faces58& instance() {
        if (!sInstance) sInstance.reset(new Faces58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a) noexcept;          // 0x0f9ebd0
    std::shared_ptr<Sheet58> mSheets[1];
    static std::unique_ptr<Faces58> sInstance;                  // 0x1cc3c40
};
struct Looks58 {
    static Looks58& instance() {
        if (!sInstance) sInstance.reset(new Looks58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a) noexcept;          // 0x0fa01f0
    std::shared_ptr<Sheet58> mSheets[1];
    static std::unique_ptr<Looks58> sInstance;                  // 0x1cc3cf8
};
struct Npcs58 {
    static Npcs58& instance() {
        if (!sInstance) sInstance.reset(new Npcs58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a, const std::shared_ptr<Sheet58>& b) noexcept;          // 0x098ac70
    std::shared_ptr<Sheet58> mSheets[2];
    static std::unique_ptr<Npcs58> sInstance;                  // 0x1cb8360
};
struct Reactions58 {
    static Reactions58& instance() {
        if (!sInstance) sInstance.reset(new Reactions58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a) noexcept;          // 0x014d2b0
    std::shared_ptr<Sheet58> mSheets[1];
    static std::unique_ptr<Reactions58> sInstance;                  // 0x1cad0a0
};
struct CranePrizes58 {
    static CranePrizes58& instance() {
        if (!sInstance) sInstance.reset(new CranePrizes58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a, const std::shared_ptr<Sheet58>& b, const std::shared_ptr<Sheet58>& c, const std::shared_ptr<Sheet58>& d) noexcept;          // 0x0148240
    std::shared_ptr<Sheet58> mSheets[4];
    static std::unique_ptr<CranePrizes58> sInstance;                  // 0x1cacf28
};
struct Fishing58 {
    static Fishing58& instance() {
        if (!sInstance) sInstance.reset(new Fishing58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a, const std::shared_ptr<Sheet58>& b) noexcept;          // 0x014bd30
    std::shared_ptr<Sheet58> mSheets[2];
    static std::unique_ptr<Fishing58> sInstance;                  // 0x1cacfe0
};
struct SavePlaces58 {
    static SavePlaces58& instance() {
        if (!sInstance) sInstance.reset(new SavePlaces58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a) noexcept;          // 0x0e0b710
    std::shared_ptr<Sheet58> mSheets[1];
    static std::unique_ptr<SavePlaces58> sInstance;                  // 0x1cc19f0
};
struct Lights58 {                                                    // 0x2440 bytes
    static Lights58& instance() {
        if (!sInstance) sInstance.reset(new Lights58);
        return *sInstance;
    }
    void take(const std::shared_ptr<Sheet58>& a) noexcept;                    // 0x014c0f0
    Lights58() : _2418(nullptr), _2420(nullptr), _2428(nullptr), _2430(nullptr) { mParts = Parts(); _2438 = 1.0f; }
    struct Parts { char _0[0x2410]; int _2410; };
    Parts mParts;
    void* _2418; void* _2420; void* _2428; void* _2430;
    float _2438;
    static std::unique_ptr<Lights58> sInstance;                      // 0x1cad098
};
struct Shaders58 {                                                   // guess, 0x20 bytes
    static Shaders58& instance() {
        if (!sInstance) sInstance.reset(new Shaders58);
        return *sInstance;
    }
    void loadInto(NOESCAPE std::shared_ptr<Ending58>* out);
    MAKER std::shared_ptr<Ending58> load() { std::shared_ptr<Ending58> made; loadInto(&made); return made; }           // 0x0897ae0
    std::shared_ptr<void> _0, _10;
    static std::unique_ptr<Shaders58> sInstance;                     // 0x1cb2990
};
struct Sounds58 {
    Sounds58();                                                      // 0x0ecc6e0
    ~Sounds58();                                                     // 0x0ec04b0
    static Sounds58& instance() { static Sounds58 sounds; return sounds; }                      // 0x1c971c0
    void openInto(NOESCAPE std::shared_ptr<Sound58>* out, int kind);
    MAKER std::shared_ptr<Sound58> open(int kind) { std::shared_ptr<Sound58> made; openInto(&made, kind); return made; }           // 0x0ed9c00
    char _0[8];
};
struct Loader58 {                                                    // Loader95a of scene_leave.cpp, 0x80 bytes
    static void destroy(Loader58* p);                                // 0x014d420
    static Loader58& instance() {
        if (!sInstance) {
            sInstance.reset(new Loader58);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    Loader58() : _30(nullptr), _38(0), _70(0) {}
    void start();                                                    // 0x0152e10
    struct Box { float32x4_t mMin = {1.17549435e-38f, 1.17549435e-38f, 1.17549435e-38f, 0}; float32x4_t mMax = {3.40282347e+38f, 3.40282347e+38f, 3.40282347e+38f, 0}; };
    std::shared_ptr<Ending58> mWait;
    char _10[0x20];
    void* _30; int _38; char _3c[4];
    Box mBox;                                                        // 0x40
    char _60[0x10];
    int _70; char _74[0xc];
    static std::unique_ptr<Loader58, void (*)(Loader58*)> sInstance;          // 0x1cad220
};
struct Store58 {                                                     // guess, 0x58 bytes
    static void destroy(Store58* p);                                 // 0x0e4bae0
    static Store58& instance() {
        if (!sInstance) {
            sInstance.reset(new Store58);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    void start();                                                    // 0x0e4e270
    void* _0[11] = {};
    static std::unique_ptr<Store58, void (*)(Store58*)> sInstance;            // 0x1cc1c28
};
void startA58(); void startB58();                                    // 0x091c240, 0x091c2d0
struct Kept58 {
    Kept58();                                                        // 0x009d3b0
    ~Kept58();                                                       // 0x009d220
    static Kept58& instance() { static Kept58 kept; return kept; }   // 0x1ca1d70
    static void start();                                             // 0x009dba0
    char _0[8];
};
struct Actors58 {
    Actors58() : _0() {}
    ~Actors58();                                                     // 0x089a300
    static Actors58& instance() { static Actors58 actors; return actors; }                      // 0x1cab410
    static void loadInto(NOESCAPE std::shared_ptr<Ending58>* out);
    static MAKER std::shared_ptr<Ending58> load() { std::shared_ptr<Ending58> made; loadInto(&made); return made; }        // 0x089a3a0
    void* _0[4];
};
struct Texts58 {                                                     // AllTexts with run counts of its own, 0x58 bytes
    Texts58();                                                       // 0x0901310
    ~Texts58();                                                      // 0x0900a10
    static Texts58& instance() {
        if (!sInstance) sInstance.reset(new Texts58);
        return *sInstance;
    }
    static void loadInto(NOESCAPE std::shared_ptr<Ending58>* out);
    static MAKER std::shared_ptr<Ending58> load() { std::shared_ptr<Ending58> made; loadInto(&made); return made; }        // 0x09037b0
    char _0[0x58];
    static std::unique_ptr<Texts58> sInstance;                       // 0x1cb2db8
};
struct Base58 {                                                      // guess: what a scene belongs to
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool isKindOf(const Type& t) const;                     // 0x28
};
struct Field58 { void start(); };
struct Ambient58 { void take(const std::shared_ptr<struct Game58>& game, const std::shared_ptr<Ambience58>& ambience); };
struct Game58 : Base58 {
    void takeSheets();
    std::weak_ptr<Base58> mWeak;                                     // 0x08
    char _18[0x90 - 0x18];
    Field58 mField;                                                  // 0x90, guess
    char _91[0x510 - 0x91];
    Ambient58 mAmbient;                                              // 0x510, guess
    char _511[0x628 - 0x511];
    Files58* mFiles;                                                 // 0x628
};
inline std::shared_ptr<Game58> gameOf58(const std::shared_ptr<Base58>& p) {                                   // dynamicPointerCast of lib/actor.h for this base
    Base58* o = p.get();
    const Type& type = TypeOf<Game58>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<Game58>(p, static_cast<Game58*>(o));
    return std::shared_ptr<Game58>();
}
MAKER std::shared_ptr<Game58> selfOf58(const std::weak_ptr<Base58>& weak) { return gameOf58(std::shared_ptr<Base58>(weak)); }        // 0x083a280
struct Both58 : Ending58 {};                                         // over when both are
void bothInto58(NOESCAPE std::shared_ptr<Both58>* out, const std::shared_ptr<Ending58>& a, const std::shared_ptr<Ending58>& b);
MAKER std::shared_ptr<Both58> both58(const std::shared_ptr<Ending58>& a, const std::shared_ptr<Ending58>& b) { std::shared_ptr<Both58> made; bothInto58(&made, a, b); return made; }     // 0x00dc880
struct Then58 { Game58* mGame; void operator()(Tag<58>) const; };
inline void Game58::takeSheets() {
    std::shared_ptr<Sheet58> animations = sheetOf58(mFiles, Name("datasheets/PlayerAnimation.gsheet", 33));
    Animations58::instance().take(animations);
    std::shared_ptr<Sheet58> faces = sheetOf58(mFiles, Name("datasheets/Facial.gsheet", 24));
    Faces58::instance().take(faces);
    std::shared_ptr<Sheet58> looks = sheetOf58(mFiles, Name("datasheets/InterestIK.gsheet", 28));
    Looks58::instance().take(looks);
    std::shared_ptr<Sheet58> npcs = sheetOf58(mFiles, Name("datasheets/Npc.gsheet", 21));
    std::shared_ptr<Sheet58> npcTraits = sheetOf58(mFiles, Name("datasheets/NpcPhysicsTraits.gsheet", 34));
    Npcs58::instance().take(npcs, npcTraits);
    std::shared_ptr<Sheet58> reactions = sheetOf58(mFiles, Name("datasheets/Reaction.gsheet", 26));
    Reactions58::instance().take(reactions);
    std::shared_ptr<Sheet58> prizes = sheetOf58(mFiles, Name("datasheets/CranePrize.gsheet", 28));
    std::shared_ptr<Sheet58> prizeTraits = sheetOf58(mFiles, Name("datasheets/CranePrizePhysicsTraits.gsheet", 41));
    std::shared_ptr<Sheet58> group1 = sheetOf58(mFiles, Name("datasheets/CranePrizeFeaturedPrizeGroup1.gsheet", 47));
    std::shared_ptr<Sheet58> group2 = sheetOf58(mFiles, Name("datasheets/CranePrizeFeaturedPrizeGroup2.gsheet", 47));
    CranePrizes58::instance().take(prizes, prizeTraits, group1, group2);
    std::shared_ptr<Ending58> shaders = Shaders58::instance().load();
    std::shared_ptr<Sheet58> lights = sheetOf58(mFiles, Name("datasheets/Light.gsheet", 23));
    Lights58::instance().take(lights);
    std::shared_ptr<Sheet58> fish = sheetOf58(mFiles, Name("datasheets/FishingFish.gsheet", 29));
    std::shared_ptr<Sheet58> spots = sheetOf58(mFiles, Name("datasheets/FishingSpot.gsheet", 29));
    Fishing58::instance().take(fish, spots);
    std::shared_ptr<Sheet58> places = sheetOf58(mFiles, Name("datasheets/AutoSaveLocation.gsheet", 34));
    SavePlaces58::instance().take(places);
    std::shared_ptr<Ambience58> ambience = ambienceOf58(mFiles, Name("kodama/environment.kar", 22));
    mAmbient.take(selfOf58(mWeak), ambience);
    Sounds58::instance().open(0);
    Sounds58::instance().open(43);
    Loader58::instance().start();
    Store58::instance().start();
    startA58();
    startB58();
    Kept58::instance().start();
    std::shared_ptr<Ending58> actors = Actors58::instance().load();
    std::shared_ptr<Ending58> texts = Texts58::instance().load();
    mField.start();
    After<Tag<58>>::end(both58(both58(shaders, actors), texts), Then58{this});
}
struct There58 { Game58* mGame; void operator()(Tag<58>) const { mGame->takeSheets(); } };
// family 0x0838b30 _ZNSt3__110__function6__funcIN6sheets7There58ENS_9allocatorIS3_EEFvNS2_3TagILi58EEEEEclEOS7_
USED void useThere58(After<Tag<58>>::Next& f, const There58& t, const Name& n, Game58& g, Sounds58& s) {
    f = t; s.open(1); sheetOf58(nullptr, n); ambienceOf58(nullptr, n); selfOf58(g.mWeak); Actors58::load(); Texts58::load(); Shaders58::instance().load();
}
}
