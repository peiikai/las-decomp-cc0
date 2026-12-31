// 0x0c6c370 _Z11createActorIL9ActorKind596E18ObjSirenInstrumentENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c6c4a0 _ZN12ActorFactory6createI18ObjSirenInstrumentEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c6c950 _Z9makeActorI18ObjSirenInstrumentENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c6d1f0 _ZNK18ObjSirenInstrument6isTypeEPK8TypeInfo
// 0x0c6d380 _ZNK18ObjSirenInstrument8typeInfoEv
// 0x0c6d3e0 _ZN18ObjSirenInstrument12registerSelfEv
// 0x0c6d4e0 _Z6lockAsI18ObjSirenInstrument11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c70320 _ZNSt3__120__shared_ptr_emplaceI18ObjSirenInstrumentNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c70330 _ZNSt3__120__shared_ptr_emplaceI18ObjSirenInstrumentNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjSirenInstrument : Type_1cab3e8 {
    ObjSirenInstrument();
    explicit ObjSirenInstrument(const ActorInit& init);
    TYPE_INFO(ObjSirenInstrument, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjSirenInstrument() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjSirenInstrument, ObjSirenInstrument>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjSirenInstrument::ObjSirenInstrument() {}
DEFINE_REGISTER_SELF(ObjSirenInstrument)
