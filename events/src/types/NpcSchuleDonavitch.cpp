// 0x0a2edd0 _Z11createActorIL9ActorKind369E18NpcSchuleDonavitchENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a2ef10 _ZN12ActorFactory6createI18NpcSchuleDonavitchEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a2f340 _ZNSt3__110shared_ptrI18NpcSchuleDonavitchED2Ev
// 0x0a2f3a0 _Z9makeActorI18NpcSchuleDonavitchENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a2f9e0 _ZNK18NpcSchuleDonavitch6isTypeEPK8TypeInfo
// 0x0a2fb10 _ZNK18NpcSchuleDonavitch8typeInfoEv
// 0x0a2fb30 _ZN18NpcSchuleDonavitch12registerSelfEv
// 0x0a2fc00 _Z6lockAsI18NpcSchuleDonavitch11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a2fd30 _ZN18NpcSchuleDonavitch14staticTypeInfoEv
// 0x0a31630 _ZNSt3__120__shared_ptr_emplaceI18NpcSchuleDonavitchNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a31640 _ZNSt3__120__shared_ptr_emplaceI18NpcSchuleDonavitchNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcSchuleDonavitch : Type_1cab3e8 {
    NpcSchuleDonavitch();
    explicit NpcSchuleDonavitch(const ActorInit& init);
    TYPE_INFO(NpcSchuleDonavitch, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcSchuleDonavitch() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcSchuleDonavitch, NpcSchuleDonavitch>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcSchuleDonavitch::NpcSchuleDonavitch() {}
DEFINE_REGISTER_SELF(NpcSchuleDonavitch)
