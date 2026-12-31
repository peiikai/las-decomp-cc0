// 0x0c20140 _ZN12ActorFactory6createI13ObjOnewayDoorEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c20570 _Z9makeActorI13ObjOnewayDoorENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c20610 _ZNSt3__110shared_ptrI13ObjOnewayDoorED2Ev
// 0x0c216c0 _ZNK13ObjOnewayDoor6isTypeEPK8TypeInfo
// 0x0c217f0 _ZNK13ObjOnewayDoor8typeInfoEv
// 0x0c21810 _ZN13ObjOnewayDoor12registerSelfEv
// 0x0c21b40 _Z6lockAsI13ObjOnewayDoor11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c21c70 _ZN13ObjOnewayDoor14staticTypeInfoEv
// 0x0c25320 _ZNSt3__120__shared_ptr_emplaceI13ObjOnewayDoorNS_9allocatorIS1_EEED2Ev
// 0x0c25350 _ZNSt3__120__shared_ptr_emplaceI13ObjOnewayDoorNS_9allocatorIS1_EEED0Ev
// 0x0c25390 _ZNSt3__120__shared_ptr_emplaceI13ObjOnewayDoorNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c253a0 _ZNSt3__120__shared_ptr_emplaceI13ObjOnewayDoorNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0c253b0 _Z11createActorIL9ActorKind419E13ObjOnewayDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c254f0 _Z11createActorIL9ActorKind420E13ObjOnewayDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjOnewayDoor : Type_1cab3e8 {
    ObjOnewayDoor();
    explicit ObjOnewayDoor(const ActorInit& init);
    TYPE_INFO(ObjOnewayDoor, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjOnewayDoor() override;
    char _b0[0x280];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjOnewayDoorObverse, ObjOnewayDoor>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjOnewayDoorReverse, ObjOnewayDoor>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjOnewayDoor::ObjOnewayDoor() {}
DEFINE_REGISTER_SELF(ObjOnewayDoor)
