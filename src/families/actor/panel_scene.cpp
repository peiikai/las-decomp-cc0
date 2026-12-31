// Asks for the level files of all panel dungeons the player has, then for the scene itself. Names are guesses; the texts are from the game.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace files {
struct Path {
    Path() : mText(nullptr), mLength(0) {}
    template <size_t N> Path(const char (&text)[N]) : mText(text), mLength(N - 1) {}
    const char* mText; size_t mLength;
};
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Data : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending { virtual bool isWhole(); };                     // a loaded file
template <int N> struct Request : virtual Data<N> {};                                                                // one that is still being read
template <int N> struct Handle {
    Handle() {}
    std::shared_ptr<Data<N>> any() const { if (mData) return mData; return mRequest; }
    std::shared_ptr<Data<N>> mData; std::shared_ptr<Request<N>> mRequest;
};
template <int N> struct Loader {                                    // ResourceLoader once more, with run counts of its own
    Loader();                                                       // 0x0fb9660
    static Loader* instance() {
        if (!sInstance) sInstance = new Loader;
        return sInstance;
    }
    void find(NOESCAPE Handle<N>* out, const Path& path);
    MAKER Handle<N> request(const Path& path) { Handle<N> handle; find(&handle, path); return handle; }              // 0x0fbbe50
    char _0[0x4b8];
    static Loader* sInstance;                                       // 0x1cc6db8
};
struct Step { virtual ~Step(); };                                    // guess: what the caller waits for
struct SceneBase1 { virtual ~SceneBase1(); }; struct SceneBase2 { virtual ~SceneBase2(); };
struct SceneJob : virtual SceneBase1, virtual SceneBase2, virtual Step {};
struct SceneTask : SceneJob {};
struct PanelBook {                                                  // the player's panels, 0x1920 bytes
    PanelBook(); ~PanelBook();                                      // 0x0cdf1c0, 0x0cdf010
    static PanelBook& instance() { if (!sInstance) sInstance.reset(new PanelBook); return *sInstance; }
    struct Owned { bool has(unsigned kind) const; };                // 0x0cdea60
    char _0[8]; Owned mOwned; char _9[0x1920 - 9];
    static std::unique_ptr<PanelBook> sInstance;                    // 0x1cb9fb8
};
struct Scenes {                                                     // guess: loads scenes one after the other
    void loadScene(std::shared_ptr<SceneJob> task, int level, std::shared_ptr<Data<30>> data, std::shared_ptr<Request<30>> request);
    MAKER void load(std::shared_ptr<SceneJob> task, int level, const Handle<30>& first) { loadScene(task, level, first.mData, first.mRequest); }      // 0x0fcffd0
};
}
struct PlayerManager {
    PlayerManager();                                                // 0x0007370
    static void destroy(PlayerManager* p);                          // 0x001bcf0
    static PlayerManager& instance() {
        if (!sInstance) {
            sInstance.reset(new PlayerManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x60]; files::Scenes mScenes; char _61[0x6c0 - 0x61];          // 0x060
    static std::unique_ptr<PlayerManager, void (*)(PlayerManager*)> sInstance;       // 0x1c97188
};
namespace files {
struct SceneState {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual int level() const noexcept;                                   // 0x038
    std::shared_ptr<Step> load();                                   // 0x000fcf0
};
struct PanelScene : SceneState {
    enum Mode : unsigned char { cNone, cNew, cPlain };
    bool isPlain() const { return mMode == cNone || mMode == cPlain; }
    std::shared_ptr<Step> load();
    void clear();                                                   // 0x08471e0
    char _8[0x408]; Mode mMode;                                     // 0x410
    Handle<30> mLevels[16];                                         // 0x418
};
void sceneInto(NOESCAPE std::shared_ptr<SceneTask>* out, PanelScene* scene);
MAKER std::shared_ptr<SceneTask> makeScene(PanelScene& scene) { std::shared_ptr<SceneTask> made; sceneInto(&made, &scene); return made; }       // 0x08472a0
// family 0x0846270 _ZN5files10PanelScene4loadEv
USED std::shared_ptr<Step> PanelScene::load() {
    if (isPlain()) return SceneState::load();
    clear();
    const Path levels[16] = {
        Path("level/PanelLv01TailCave/PanelLv01TailCave.lvb"),
        Path("level/PanelLv02BottleGrotto/PanelLv02BottleGrotto.lvb"),
        Path("level/PanelLv03KeyCavern/PanelLv03KeyCavern.lvb"),
        Path("level/PanelLv04AnglersTunnel/PanelLv04AnglersTunnel.lvb"),
        Path("level/PanelLv05CatfishsMaw/PanelLv05CatfishsMaw.lvb"),
        Path("level/PanelLv06FaceShrine/PanelLv06FaceShrine.lvb"),
        Path("level/PanelLv07EagleTower/PanelLv07EagleTower.lvb"),
        Path("level/PanelLv08TurtleRock/PanelLv08TurtleRock.lvb"),
        Path("level/PanelLv09WindFishsEgg/PanelLv09WindFishsEgg.lvb"),
        Path("level/PanelLv10ClothesDungeon/PanelLv10ClothesDungeon.lvb"),
        Path("level/PanelLv11PanelOnlyDungeon/PanelLv11PanelOnlyDungeon.lvb"),
    };
    PanelBook& book = PanelBook::instance();
    for (size_t i = 0; i < 16; ++i) {
        if (i == 0 || book.mOwned.has(i)) mLevels[i] = Loader<30>::instance()->request(levels[i]);
    }
    std::shared_ptr<SceneTask> scene = makeScene(*this);
    PlayerManager::instance().mScenes.load(scene, level() + 1, Handle<30>());
    return scene;
}
// Not in the game: keeps the makers from knowing their arguments.
USED void otherUses(PanelScene* scene, Scenes* scenes, int level, const Handle<30>& first, std::shared_ptr<SceneTask>* made, Handle<30>* file, const Path& name) {
    *made = makeScene(*scene);
    scenes->load(*made, level, first);
    *file = Loader<30>::instance()->request(name);
}
}
