// 0x008cee0 _Z11createActorIL9ActorKind454E12AreaWaterBoxENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x008d020 _ZN12ActorFactory6createI12AreaWaterBoxEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x008d450 _ZNSt3__110shared_ptrI12AreaWaterBoxED2Ev
// 0x008d4b0 _Z9makeActorI12AreaWaterBoxENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x008dbb0 _ZNK12AreaWaterBox6isTypeEPK8TypeInfo
// 0x008dce0 _ZNK12AreaWaterBox8typeInfoEv
// 0x008dd00 _ZN12AreaWaterBox12registerSelfEv
// 0x008ddb0 _Z6lockAsI12AreaWaterBox11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x008dee0 _ZN12AreaWaterBox14staticTypeInfoEv
// 0x008f400 _ZNSt3__120__shared_ptr_emplaceI12AreaWaterBoxNS_9allocatorIS1_EEED2Ev
// 0x008f430 _ZNSt3__120__shared_ptr_emplaceI12AreaWaterBoxNS_9allocatorIS1_EEED0Ev
// 0x008f470 _ZNSt3__120__shared_ptr_emplaceI12AreaWaterBoxNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x008f480 _ZNSt3__120__shared_ptr_emplaceI12AreaWaterBoxNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct AreaWaterBox final : Type_1cab3e8 {
    AreaWaterBox();
    explicit AreaWaterBox(const ActorInit& init);
    TYPE_INFO(AreaWaterBox, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~AreaWaterBox() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaWaterBox, AreaWaterBox>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaWaterBox::AreaWaterBox() {}
DEFINE_REGISTER_SELF(AreaWaterBox)
