// build: lto
// The play reports: one class for each kind of event, with a buffer that is large enough for all of its entries.
// The event names, the sizes and the names of nn are from the game, the other names are guesses.
#include <cstdlib>
#include <memory>
#define KEEP __attribute__((used))

namespace nn {
namespace account { struct Uid { unsigned long mId[2]; }; }
namespace mem { struct StandardAllocator { void* Allocate(size_t size) noexcept; }; }
namespace prepo {
struct PlayReport {
    PlayReport() noexcept;
    void Clear() noexcept;
    unsigned SetEventId(const char* id) noexcept;
    void SetBuffer(void* buffer, size_t size) noexcept;
    unsigned Save(const account::Uid& user) noexcept;
    void* _0[7];
};
}}
extern nn::mem::StandardAllocator gAllocator;    // 0x1cab190

namespace per {
struct User {
    User() : mId(), mIsOpen(false) {}            // not constexpr: set up on first use
    nn::account::Uid mId;
    bool mIsOpen;
};
inline User& currentUser() { static User user; return user; }                    // 0x1ca1d58
KEEP void setUser(const nn::account::Uid& id) { currentUser().mId = id; currentUser().mIsOpen = true; }

inline void send(nn::prepo::PlayReport& report) {
    nn::account::Uid user = currentUser().mId;
    report.Save(user);
}

template <class Event> struct Report {
    KEEP Report();
    virtual ~Report();
    KEEP void save() { send(mReport); }
    size_t mSize = Event::cSize;                 // 0x08
    nn::prepo::PlayReport mReport;               // 0x10
    std::unique_ptr<void, void (*)(void*)> mBuffer{gAllocator.Allocate(mSize), free};   // 0x48
};
template <class Event> Report<Event>::Report() {
    mReport.SetEventId(Event::name());
    mReport.SetBuffer(mBuffer.get(), mSize);
}
template <class Event> Report<Event>::~Report() {
    mReport.Clear();
    mBuffer.reset();
}
#define REPORT(event, size, id) struct event { enum : size_t { cSize = size }; static const char* name() { return id; } }; template struct Report<event>;
REPORT(Clear, 523, "clear")
REPORT(Dead, 1173, "dead")
REPORT(GetItem, 783, "get_item")
REPORT(PlayMinigame, 653, "play_minigame")
REPORT(Warp, 653, "warp")
REPORT(FishingResult, 1173, "fishing_result")
REPORT(Mappin, 1823, "mappin")
REPORT(PanelDungeon, 9363, "panel_dungeon")
REPORT(PanelPlus, 11183, "panel_plus")
REPORT(PanelTheme, 783, "panel_theme")
REPORT(AmiiboTouchedId, 913, "amiibo_touched_id")
REPORT(AmiiboGetPanel, 653, "amiibo_get_panel")
REPORT(AmiiboTouchedCount, 913, "amiibo_touched_count")
REPORT(AmiiboWriteDungeon, 653, "amiibo_write_dungeon")
REPORT(AmiiboReadDungeon, 653, "amiibo_read_dungeon")
}
// family 0x0df6d40 _ZN3per6ReportINS_5ClearEEC2Ev
// family 0x0df7f30 _ZN3per6ReportINS_5ClearEED2Ev
// family 0x0df6db0 _ZN3per6ReportINS_4DeadEEC2Ev
// family 0x0df7e60 _ZN3per6ReportINS_4DeadEED2Ev
// family 0x0df6e20 _ZN3per6ReportINS_7GetItemEEC2Ev
// family 0x0df7d90 _ZN3per6ReportINS_7GetItemEED2Ev
// family 0x0df6e90 _ZN3per6ReportINS_12PlayMinigameEEC2Ev
// family 0x0df7cc0 _ZN3per6ReportINS_12PlayMinigameEED2Ev
// family 0x0df6f00 _ZN3per6ReportINS_4WarpEEC2Ev
// family 0x0df7bf0 _ZN3per6ReportINS_4WarpEED2Ev
// family 0x0df6f70 _ZN3per6ReportINS_13FishingResultEEC2Ev
// family 0x0df7b20 _ZN3per6ReportINS_13FishingResultEED2Ev
// family 0x0df6fe0 _ZN3per6ReportINS_6MappinEEC2Ev
// family 0x0df7a50 _ZN3per6ReportINS_6MappinEED2Ev
// family 0x0df7050 _ZN3per6ReportINS_12PanelDungeonEEC2Ev
// family 0x0df7980 _ZN3per6ReportINS_12PanelDungeonEED2Ev
// family 0x0df70c0 _ZN3per6ReportINS_9PanelPlusEEC2Ev
// family 0x0df78b0 _ZN3per6ReportINS_9PanelPlusEED2Ev
// family 0x0df7130 _ZN3per6ReportINS_10PanelThemeEEC2Ev
// family 0x0df77e0 _ZN3per6ReportINS_10PanelThemeEED2Ev
// family 0x0df71a0 _ZN3per6ReportINS_15AmiiboTouchedIdEEC2Ev
// family 0x0df7710 _ZN3per6ReportINS_15AmiiboTouchedIdEED2Ev
// family 0x0df7210 _ZN3per6ReportINS_14AmiiboGetPanelEEC2Ev
// family 0x0df7640 _ZN3per6ReportINS_14AmiiboGetPanelEED2Ev
// family 0x0df7280 _ZN3per6ReportINS_18AmiiboTouchedCountEEC2Ev
// family 0x0df7570 _ZN3per6ReportINS_18AmiiboTouchedCountEED2Ev
// family 0x0df72f0 _ZN3per6ReportINS_18AmiiboWriteDungeonEEC2Ev
// family 0x0df74a0 _ZN3per6ReportINS_18AmiiboWriteDungeonEED2Ev
// family 0x0df7360 _ZN3per6ReportINS_17AmiiboReadDungeonEEC2Ev
// family 0x0df73d0 _ZN3per6ReportINS_17AmiiboReadDungeonEED2Ev
// family 0x0df3d20 _ZN3per6ReportINS_5ClearEE4saveEv
