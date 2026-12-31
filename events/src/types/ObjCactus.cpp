// 0x0ab3010 _Z11createActorIL9ActorKind233E9ObjCactusENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ab3150 _ZN12ActorFactory6createI9ObjCactusEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ab3580 _ZNSt3__110shared_ptrI9ObjCactusED2Ev
// 0x0ab35e0 _Z9makeActorI9ObjCactusENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0ab4240 _ZNK9ObjCactus6isTypeEPK8TypeInfo
// 0x0ab4370 _ZNK9ObjCactus8typeInfoEv
// 0x0ab4390 _ZN9ObjCactus12registerSelfEv
// 0x0ab4440 _Z6lockAsI9ObjCactus11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ab4570 _ZN9ObjCactus14staticTypeInfoEv
// 0x0ab45c0 _ZNSt3__120__shared_ptr_emplaceI9ObjCactusNS_9allocatorIS1_EEED2Ev
// 0x0ab45f0 _ZNSt3__120__shared_ptr_emplaceI9ObjCactusNS_9allocatorIS1_EEED0Ev
// 0x0ab4630 _ZNSt3__120__shared_ptr_emplaceI9ObjCactusNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0ab4640 _ZNSt3__120__shared_ptr_emplaceI9ObjCactusNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjCactus : Type_1cab3e8 {
    ObjCactus();
    explicit ObjCactus(const ActorInit& init);
    TYPE_INFO(ObjCactus, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjCactus() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjCactus, ObjCactus>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjCactus::ObjCactus() {}
DEFINE_REGISTER_SELF(ObjCactus)
