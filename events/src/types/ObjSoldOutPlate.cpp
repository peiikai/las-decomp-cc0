// 0x0c74920 _Z11createActorIL9ActorKind534E15ObjSoldOutPlateENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c74a60 _ZN12ActorFactory6createI15ObjSoldOutPlateEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c74e90 _ZNSt3__110shared_ptrI15ObjSoldOutPlateED2Ev
// 0x0c74ef0 _Z9makeActorI15ObjSoldOutPlateENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c75570 _ZNK15ObjSoldOutPlate6isTypeEPK8TypeInfo
// 0x0c756a0 _ZNK15ObjSoldOutPlate8typeInfoEv
// 0x0c756c0 _ZN15ObjSoldOutPlate12registerSelfEv
// 0x0c75770 _Z6lockAsI15ObjSoldOutPlate11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c758a0 _ZN15ObjSoldOutPlate14staticTypeInfoEv
// 0x0c758f0 _ZNSt3__120__shared_ptr_emplaceI15ObjSoldOutPlateNS_9allocatorIS1_EEED2Ev
// 0x0c75920 _ZNSt3__120__shared_ptr_emplaceI15ObjSoldOutPlateNS_9allocatorIS1_EEED0Ev
// 0x0c75960 _ZNSt3__120__shared_ptr_emplaceI15ObjSoldOutPlateNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c75970 _ZNSt3__120__shared_ptr_emplaceI15ObjSoldOutPlateNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjSoldOutPlate : Type_1cab3e8 {
    ObjSoldOutPlate();
    explicit ObjSoldOutPlate(const ActorInit& init);
    TYPE_INFO(ObjSoldOutPlate, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjSoldOutPlate() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjSoldOutPlate, ObjSoldOutPlate>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjSoldOutPlate::ObjSoldOutPlate() {}
DEFINE_REGISTER_SELF(ObjSoldOutPlate)
