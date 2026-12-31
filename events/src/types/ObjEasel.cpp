// 0x0b3a160 _Z11createActorIL9ActorKind316E8ObjEaselENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b3a2a0 _ZN12ActorFactory6createI8ObjEaselEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b3a6d0 _ZNSt3__110shared_ptrI8ObjEaselED2Ev
// 0x0b3a730 _Z9makeActorI8ObjEaselENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b3ae20 _ZNK8ObjEasel6isTypeEPK8TypeInfo
// 0x0b3af50 _ZNK8ObjEasel8typeInfoEv
// 0x0b3af70 _ZN8ObjEasel12registerSelfEv
// 0x0b3b480 _Z6lockAsI8ObjEasel11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b3b5b0 _ZN8ObjEasel14staticTypeInfoEv
// 0x0b3dd70 _ZNSt3__120__shared_ptr_emplaceI8ObjEaselNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b3dd80 _ZNSt3__120__shared_ptr_emplaceI8ObjEaselNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjEasel : Type_1cab3e8 {
    ObjEasel();
    explicit ObjEasel(const ActorInit& init);
    TYPE_INFO(ObjEasel, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjEasel() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjEasel, ObjEasel>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjEasel::ObjEasel() {}
DEFINE_REGISTER_SELF(ObjEasel)
