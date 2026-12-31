// 0x0c288a0 _Z11createActorIL9ActorKind554E11ObjPedestalENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c289e0 _ZN12ActorFactory6createI11ObjPedestalEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c28e10 _ZNSt3__110shared_ptrI11ObjPedestalED2Ev
// 0x0c28e70 _Z9makeActorI11ObjPedestalENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c29b90 _ZNK11ObjPedestal6isTypeEPK8TypeInfo
// 0x0c29cc0 _ZNK11ObjPedestal8typeInfoEv
// 0x0c29ce0 _ZN11ObjPedestal12registerSelfEv
// 0x0c29d90 _Z6lockAsI11ObjPedestal11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c29ec0 _ZN11ObjPedestal14staticTypeInfoEv
// 0x0c2d970 _ZNSt3__120__shared_ptr_emplaceI11ObjPedestalNS_9allocatorIS1_EEED2Ev
// 0x0c2d9a0 _ZNSt3__120__shared_ptr_emplaceI11ObjPedestalNS_9allocatorIS1_EEED0Ev
// 0x0c2d9e0 _ZNSt3__120__shared_ptr_emplaceI11ObjPedestalNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c2d9f0 _ZNSt3__120__shared_ptr_emplaceI11ObjPedestalNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjPedestal : Type_1cab3e8 {
    ObjPedestal();
    explicit ObjPedestal(const ActorInit& init);
    TYPE_INFO(ObjPedestal, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjPedestal() override;
    char _b0[0x240];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjPedestal, ObjPedestal>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjPedestal::ObjPedestal() {}
DEFINE_REGISTER_SELF(ObjPedestal)
