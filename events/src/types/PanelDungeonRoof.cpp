// 0x0b31a90 _Z11createActorIL9ActorKind605E16PanelDungeonRoofENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b31bd0 _ZN12ActorFactory6createI16PanelDungeonRoofEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b32000 _ZNSt3__110shared_ptrI16PanelDungeonRoofED2Ev
// 0x0b32060 _Z9makeActorI16PanelDungeonRoofENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b32380 _ZNK16PanelDungeonRoof6isTypeEPK8TypeInfo
// 0x0b32390 _ZNK16PanelDungeonRoof8typeInfoEv
// 0x0b323b0 _ZN16PanelDungeonRoof12registerSelfEv
// 0x0b327c0 _Z6lockAsI16PanelDungeonRoof11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b328f0 _ZN16PanelDungeonRoof14staticTypeInfoEv
// 0x0b32990 _ZN16PanelDungeonRoof9checkTypeEPK8TypeInfo
// 0x0b32ec0 _ZNSt3__120__shared_ptr_emplaceI16PanelDungeonRoofNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b32f00 _ZNSt3__120__shared_ptr_emplaceI16PanelDungeonRoofNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjDungeonRoof : Type_1cab3e8 {
    ObjDungeonRoof();
    TYPE_INFO(ObjDungeonRoof, Type_1cab3e8);
};

struct PanelDungeonRoof : ObjDungeonRoof {
    PanelDungeonRoof();
    explicit PanelDungeonRoof(const ActorInit& init);
    TYPE_INFO(PanelDungeonRoof, ObjDungeonRoof);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~PanelDungeonRoof() override;
    char _b0[0x360];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelDungeonRoof, PanelDungeonRoof>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelDungeonRoof::PanelDungeonRoof() {}
DEFINE_REGISTER_SELF(PanelDungeonRoof)
