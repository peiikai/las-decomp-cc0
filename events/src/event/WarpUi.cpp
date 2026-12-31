// "WarpUI" event system: the map on which the player chooses where the ocarina takes him.
#include "event/FlowPlayer.h"
#include "event/Handlers.h"
#include "game/GameState.h"
#include "game/Hud.h"
#include "game/LoadManager.h"
#include "game/PanelDungeon.h"
#include "game/World.h"
#include "util/SharedCast.h"

// What is special about the place the player is in (names are guesses).
struct PlaceState {  // Type_1cab238
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    TYPE_INFO_ROOT(PlaceState);
};
struct LevelPlaceState : PlaceState {  // Type_1cab2c0
    TYPE_INFO(LevelPlaceState, PlaceState);
};
struct Type_1cb2298 : LevelPlaceState {
    TYPE_INFO(Type_1cb2298, LevelPlaceState);
};

class PlayStatistics {
public:
    void addWarp(int point);  // 0x0df4960, tells Nintendo's "ToWarpPointId"
};

namespace event {

// The places the ocarina can take the player to, as the game's data describes them.
struct WarpPointRow {
    char _00[0x18];
    const char* mLocator;  // 0x18
    unsigned mLocatorLength;  // 0x20
    ore::StringView locator() const { return ore::StringView(mLocator, mLocatorLength, ore::StringView::cChecked); }
};
struct WarpPointRef {
    std::shared_ptr<const void> mFile;  // 0x00
    const WarpPointRow* mRow;           // 0x10
};
struct WarpPointData {
    static WarpPointData& instance() {
        if (!sInstance) sInstance = new WarpPointData();
        return *sInstance;
    }
    WarpPointRef find(int point) const;  // 0x0825970

    std::shared_ptr<const void> mFile;  // 0x00
    const WarpPointRow* mRows[64];      // 0x10
    void* _210;

    static WarpPointData* sInstance;  // 0x1cb24f8
};

// The choice on the warp map; ends when it is made (names are guesses).
class WarpSelection : public Waitable {
public:
    char _00[0x58];
    int mPoint;  // 0x60, negative if the player went back
};

struct WarpScreen : Screen {
    class Type : public ScreenType {};
    std::shared_ptr<WarpSelection> selection() const { return mSelection; }
    virtual void _68();
    virtual void _70();
    virtual void _78();
    virtual void _80();
    virtual void _88();
    virtual void _90();
    virtual void _98();
    virtual void _a0();
    virtual void _a8();
    virtual void _b0();
    virtual void cancel();  // slot 0xb8

    char _0008[0x62e0];
    std::shared_ptr<WarpSelection> mSelection;  // 0x62e8
    char _62f8[2];
    bool mIsDone;                               // 0x62fa
};

// Placeholder name: which map the player sees.
class MapState {
public:
    MapState() {
        for (int& value : _1c) value = 0;
    }
    static MapState& instance() {
        if (sInstance == nullptr) sInstance = new MapState;
        return *sInstance;
    }
    static int screenKind();  // 0x0ede240, the unused object is removed by the linker

    void* _00[3] = {};
    uint8_t _18 = 0xff;
    int _1c[45];
    std::function<void()> _d0[6];

    static MapState* sInstance;  // 0x1cc3228
};
static_assert(sizeof(MapState) == 0x1f0, "size");

namespace warp_ui {

// 0x07e8ec0 _ZN5event7warp_ui4ShowERKNS_9ActionArgE
// 0x07e9aa0 _ZZN5event7warp_ui4ShowERKNS_9ActionArgEENK3$_3clEv
// 0x07e9c50 _ZZN5event7warp_ui4ShowERKNS_9ActionArgEENK3$_2clEv
// 0x07ea310 _ZZZN5event7warp_ui4ShowERKNS_9ActionArgEENK3$_2clEvENKUlvE_clEv
// closed 0x7e9eb0: 0x7ea4c0, 0xf90a90 and 0xf920e0 also use the one ScreenManager, the game's version does not take it as an argument
// 0x07e9eb0 _ZN13ScreenManager4findIN5event10WarpScreenEEE12LockedScreenIT_Ei
// 0x07ea110 _ZNSt3__110shared_ptrIN5event13WarpSelectionEED2Ev
// 0x07ea170 _ZNSt3__110shared_ptrIN5event10WarpScreenEED2Ev
// 0x07ea1d0 _ZN12LockedScreenIN5event10WarpScreenEED2Ev
// 0x07ea220 _ZN12LockedScreenIN5event10WarpScreenEED0Ev
ActionResult Show(const ActionArg&) {
    int kind = MapState::instance().screenKind();
    auto shown = waitFor(ScreenManager::instance().open(kind), [] {});
    ActionResult result = runAfter(shown, [kind]() -> ActionResult {
        LockedScreen<WarpScreen> screen = ScreenManager::instance().find<WarpScreen>(kind);
        if (!screen) return nullptr;
        return waitFor(screen.get()->selection(), [kind] {
            LockedScreen<WarpScreen> screen = ScreenManager::instance().find<WarpScreen>(kind);
            if (screen) screen.get()->cancel();
        });
    }, [] { return std::shared_ptr<ActionTask>(); });
    whenEnded(LoadManager::instance().current(), [kind] { ScreenManager::instance().close(kind); });
    return result;
}

// 0x07ea4c0 _ZN5event7warp_ui22JumpToSelectedLocationERKNS_9ActionArgE
ActionResult JumpToSelectedLocation(const ActionArg& arg) {
    FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
    int kind = MapState::instance().screenKind();
    LockedScreen<WarpScreen> screen = ScreenManager::instance().find<WarpScreen>(kind);
    if (!screen || !screen.get()->mIsDone) return nullptr;
    int point = screen.get()->mSelection->mPoint;
    if (point < 0) return nullptr;
    std::shared_ptr<PostEffects> effects = World::instance().mScene->findPostEffects();
    std::shared_ptr<LevelPlaceState> place = castTo<LevelPlaceState>(effects->mPlaceState);
    std::shared_ptr<Type_1cb2298> special = castTo<Type_1cb2298>(effects->mPlaceState);
    if (gGameData.mCurrentDungeon != 0xff || special) {
        if (PanelDungeonManager::instance().mIsActive) {
            restartPanelDungeon(&PanelDungeonManager::instance());
            ore::StringView level = gGameData.mSave->mLevelName;
            FlowPlayer* player = arg.context()->mFlow->lockOwner()->mPlayer;
            ore::StringView locator = "OcarinaWarpPoint";
            if (player != nullptr) player->requestJump(level, locator, nn::util::Vector3f::ConstantZero);
        } else {
            ore::StringView locator = "OcarinaWarpPoint";
            if (player != nullptr) player->requestWarp(locator, nn::util::Vector3f::ConstantZero);
        }
        return nullptr;
    }
    WarpPointRef row = WarpPointData::instance().find(point);
    if (!row.mRow) return nullptr;
    ore::StringView locator = row.mRow->locator();
    if (locator.empty()) return nullptr;
    ore::StringView level = "Field";
    if (player != nullptr) player->requestJump(level, locator, nn::util::Vector3f::ConstantZero);
    World::instance().mStatistics->addWarp(point);
    return nullptr;
}

// 0x07eaf30 _ZN5event7warp_ui9GetResultEv
int GetResult() {
    int kind = MapState::instance().screenKind();
    LockedScreen<WarpScreen> screen = ScreenManager::instance().find<WarpScreen>(kind);
    if (!screen || !screen.get()->mIsDone) return false;
    return screen.get()->mSelection->mPoint >= 0;
}

}  // namespace warp_ui

}  // namespace event
