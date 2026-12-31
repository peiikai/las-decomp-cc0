// 0x0c90320 _Z11createActorIL9ActorKind314E12ObjTelephoneENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c90460 _ZN12ActorFactory6createI12ObjTelephoneEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c90890 _ZNSt3__110shared_ptrI12ObjTelephoneED2Ev
// 0x0c908f0 _Z9makeActorI12ObjTelephoneENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c911f0 _ZNK12ObjTelephone6isTypeEPK8TypeInfo
// 0x0c91320 _ZNK12ObjTelephone8typeInfoEv
// 0x0c91340 _ZN12ObjTelephone12registerSelfEv
// 0x0c91770 _Z6lockAsI12ObjTelephone11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c918a0 _ZN12ObjTelephone14staticTypeInfoEv
// 0x0c94630 _ZNSt3__120__shared_ptr_emplaceI12ObjTelephoneNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c94640 _ZNSt3__120__shared_ptr_emplaceI12ObjTelephoneNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjTelephone : Type_1cab3e8 {
    ObjTelephone();
    explicit ObjTelephone(const ActorInit& init);
    TYPE_INFO(ObjTelephone, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjTelephone() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjTelephone, ObjTelephone>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjTelephone::ObjTelephone() {}
DEFINE_REGISTER_SELF(ObjTelephone)
