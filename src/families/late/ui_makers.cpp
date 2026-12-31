// build: lto ui_shared_part.cpp
// Makers of the parts of a screen: each one makes a part for one layout file. The names of the classes are guesses.
#include "actor/std.h"
#include "ui/LayoutPart.h"
namespace ui {
struct MarkStairs : Mark {
    explicit MarkStairs(const StringView& file) : Mark(file) {}
    ~MarkStairs() override;
    Animation md0, me8;
    int m100 = 0;
};
struct MarkPassage : Mark {
    explicit MarkPassage(const StringView& file) : Mark(file) {}
    ~MarkPassage() override;
    Animation md0;
};
struct EditStepLink : SharedPart {
    explicit EditStepLink(const StringView& file) : SharedPart(file) {}
    ~EditStepLink() override;
    void* m88 = nullptr;                            // belongs to m78, together an Animation
    Animation m90, ma8, mc0;
    void* md8 = nullptr;
};
struct PanelBlock : SharedPart {
    explicit PanelBlock(const StringView& file) : SharedPart(file) {}
    ~PanelBlock() override;
    void* m88 = nullptr;                            // belongs to m78, together an Animation
    Animation m90, ma8;
    int mc0 = 0;
};
struct WarpPoint : SharedPart {
    explicit WarpPoint(const StringView& file) : SharedPart(file) {}
    ~WarpPoint() override;
    void* m88 = nullptr;                            // belongs to m78, together an Animation
    Animation m90, ma8, mc0, md8, mf0;
    bool m108 = false, m109 = false;
    Animation m110;
};
struct MarkBoss : LayoutPart {
    explicit MarkBoss(const StringView& file);
    ~MarkBoss() override;
    char _78[0x58];
};
struct MarkTreasure : LayoutPart {
    explicit MarkTreasure(const StringView& file);
    ~MarkTreasure() override;
    char _78[0x58];
};
struct MarkDoor : LayoutPart {
    explicit MarkDoor(const StringView& file);
    ~MarkDoor() override;
    char _78[0x58];
};
struct MarkDoor2 : LayoutPart {
    explicit MarkDoor2(const StringView& file);
    ~MarkDoor2() override;
    char _78[0x58];
};
struct MarkDoorOneWay : LayoutPart {
    explicit MarkDoorOneWay(const StringView& file);
    ~MarkDoorOneWay() override;
    char _78[0x58];
};
struct MarkLock : LayoutPart {
    explicit MarkLock(const StringView& file);
    ~MarkLock() override;
    char _78[0x58];
};
struct Panel11 : LayoutPart {
    explicit Panel11(const StringView& file);
    ~Panel11() override;
    char _78[0x380];
};
// Every class is always made with the same text, so the compiler puts it into the function that makes the object (std::make_shared).
// Two users, or it would be put into them.
template <int> __attribute__((used)) void makeAll(std::shared_ptr<LayoutPart>* out) {
    out[0] = std::make_shared<Mark>("Dg_DgnIronBall.bflyt");
    out[1] = std::make_shared<Mark>("Dg_DgnStepUp.bflyt");
    out[2] = std::make_shared<Mark>("Dg_DgnWarp.bflyt");
    out[3] = std::make_shared<MarkStairs>("Dg_DgnStepDown.bflyt");
    out[4] = std::make_shared<MarkStairs>("Dg_DgnStepUp.bflyt");
    out[5] = std::make_shared<MarkPassage>("Dg_DgnBombWall.bflyt");
    out[6] = std::make_shared<MarkPassage>("Pd_DgnPassJoint.bflyt");
    out[7] = std::make_shared<EditStepLink>("Pd_EditStepLink.bflyt");
    out[8] = std::make_shared<PanelBlock>("Pd_PanelBlock.bflyt");
    out[9] = std::make_shared<WarpPoint>("Gm_MapWarpPoint.bflyt");
    out[10] = std::make_shared<MarkBoss>("Dg_DgnBoss.bflyt");
    out[11] = std::make_shared<MarkTreasure>("Dg_DgnTresure.bflyt");
    out[12] = std::make_shared<MarkDoor>("Dg_DgnDoor.bflyt");
    out[13] = std::make_shared<MarkDoor2>("Dg_DgnDoor.bflyt");
    out[14] = std::make_shared<MarkDoorOneWay>("Dg_DgnDoorOneWay.bflyt");
    out[15] = std::make_shared<MarkLock>("Dg_DgnLockBlock.bflyt");
    out[16] = std::make_shared<Panel11>("Pd_Panel11.bflyt");
}
template void makeAll<1>(std::shared_ptr<LayoutPart>*);
template void makeAll<2>(std::shared_ptr<LayoutPart>*);
}
// family 0x0e830b0 _ZNSt3__110shared_ptrIN2ui4MarkEE11make_sharedIJRA21_KcEEES3_DpOT_
// family 0x0e83220 _ZNSt3__110shared_ptrIN2ui4MarkEE11make_sharedIJRA19_KcEEES3_DpOT_
// family 0x0e847d0 _ZNSt3__110shared_ptrIN2ui4MarkEE11make_sharedIJRA17_KcEEES3_DpOT_
// family 0x0e84150 _ZNSt3__110shared_ptrIN2ui10MarkStairsEE11make_sharedIJRA21_KcEEES3_DpOT_
// family 0x0e84330 _ZNSt3__110shared_ptrIN2ui10MarkStairsEE11make_sharedIJRA19_KcEEES3_DpOT_
// family 0x0e844b0 _ZNSt3__110shared_ptrIN2ui11MarkPassageEE11make_sharedIJRA21_KcEEES3_DpOT_
// family 0x0e84940 _ZNSt3__110shared_ptrIN2ui11MarkPassageEE11make_sharedIJRA22_KcEEES3_DpOT_
// family 0x0f18b30 _ZNSt3__110shared_ptrIN2ui12EditStepLinkEE11make_sharedIJRA22_KcEEES3_DpOT_
// family 0x0f5fc00 _ZNSt3__110shared_ptrIN2ui10PanelBlockEE11make_sharedIJRA20_KcEEES3_DpOT_
// family 0x0f9b1d0 _ZNSt3__110shared_ptrIN2ui9WarpPointEE11make_sharedIJRA22_KcEEES3_DpOT_
// family 0x0e82e40 _ZNSt3__110shared_ptrIN2ui8MarkBossEE11make_sharedIJRA17_KcEEES3_DpOT_
// family 0x0e83930 _ZNSt3__110shared_ptrIN2ui12MarkTreasureEE11make_sharedIJRA20_KcEEES3_DpOT_
// family 0x0e83ad0 _ZNSt3__110shared_ptrIN2ui8MarkDoorEE11make_sharedIJRA17_KcEEES3_DpOT_
// family 0x0e83c70 _ZNSt3__110shared_ptrIN2ui9MarkDoor2EE11make_sharedIJRA17_KcEEES3_DpOT_
// family 0x0e83fb0 _ZNSt3__110shared_ptrIN2ui14MarkDoorOneWayEE11make_sharedIJRA23_KcEEES3_DpOT_
// family 0x0e84690 _ZNSt3__110shared_ptrIN2ui8MarkLockEE11make_sharedIJRA22_KcEEES3_DpOT_
// family 0x0f5fac0 _ZNSt3__110shared_ptrIN2ui7Panel11EE11make_sharedIJRA17_KcEEES3_DpOT_
