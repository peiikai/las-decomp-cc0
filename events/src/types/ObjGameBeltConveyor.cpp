// 0x00523c0 _ZNSt3__110shared_ptrI19ObjGameBeltConveyorED2Ev
// 0x0054a70 _ZN19ObjGameBeltConveyor14staticTypeInfoEv
// 0x0b956a0 _Z11createActorIL9ActorKind458E19ObjGameBeltConveyorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b957e0 _ZN12ActorFactory6createI19ObjGameBeltConveyorEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b95c10 _Z9makeActorI19ObjGameBeltConveyorENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b965c0 _ZNK19ObjGameBeltConveyor6isTypeEPK8TypeInfo
// 0x0b966f0 _ZNK19ObjGameBeltConveyor8typeInfoEv
// 0x0b96710 _ZN19ObjGameBeltConveyor12registerSelfEv
// 0x0b967e0 _Z6lockAsI19ObjGameBeltConveyor11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b96ef0 _ZNSt3__120__shared_ptr_emplaceI19ObjGameBeltConveyorNS_9allocatorIS1_EEED2Ev
// 0x0b96f20 _ZNSt3__120__shared_ptr_emplaceI19ObjGameBeltConveyorNS_9allocatorIS1_EEED0Ev
// 0x0b96f60 _ZNSt3__120__shared_ptr_emplaceI19ObjGameBeltConveyorNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b96f70 _ZNSt3__120__shared_ptr_emplaceI19ObjGameBeltConveyorNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjGameBeltConveyor : Type_1cab3e8 {
    ObjGameBeltConveyor();
    explicit ObjGameBeltConveyor(const ActorInit& init);
    TYPE_INFO(ObjGameBeltConveyor, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjGameBeltConveyor() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjGameBeltConveyor, ObjGameBeltConveyor>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjGameBeltConveyor::ObjGameBeltConveyor() {}
DEFINE_REGISTER_SELF(ObjGameBeltConveyor)
