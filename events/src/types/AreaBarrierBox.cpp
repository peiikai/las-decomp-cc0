// 0x0040b40 _Z11createActorIL9ActorKind538E14AreaBarrierBoxENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0040c80 _ZN12ActorFactory6createI14AreaBarrierBoxEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x00410b0 _ZNSt3__110shared_ptrI14AreaBarrierBoxED2Ev
// 0x0041110 _Z9makeActorI14AreaBarrierBoxENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0041660 _ZNK14AreaBarrierBox6isTypeEPK8TypeInfo
// 0x0041790 _ZNK14AreaBarrierBox8typeInfoEv
// 0x00417b0 _ZN14AreaBarrierBox12registerSelfEv
// 0x0041860 _Z6lockAsI14AreaBarrierBox11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0041990 _ZN14AreaBarrierBox14staticTypeInfoEv
// 0x0042230 _ZNSt3__120__shared_ptr_emplaceI14AreaBarrierBoxNS_9allocatorIS1_EEED2Ev
// 0x0042260 _ZNSt3__120__shared_ptr_emplaceI14AreaBarrierBoxNS_9allocatorIS1_EEED0Ev
// 0x00422a0 _ZNSt3__120__shared_ptr_emplaceI14AreaBarrierBoxNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x00422b0 _ZNSt3__120__shared_ptr_emplaceI14AreaBarrierBoxNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct AreaBarrierBox final : Type_1cab3e8 {
    AreaBarrierBox();
    explicit AreaBarrierBox(const ActorInit& init);
    TYPE_INFO(AreaBarrierBox, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~AreaBarrierBox() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaBarrierBox, AreaBarrierBox>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaBarrierBox::AreaBarrierBox() {}
DEFINE_REGISTER_SELF(AreaBarrierBox)
