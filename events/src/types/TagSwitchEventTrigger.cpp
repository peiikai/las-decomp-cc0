// 0x0e33020 _Z11createActorIL9ActorKind430E21TagSwitchEventTriggerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0e33160 _ZN12ActorFactory6createI21TagSwitchEventTriggerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0e33590 _ZNSt3__110shared_ptrI21TagSwitchEventTriggerED2Ev
// 0x0e335f0 _Z9makeActorI21TagSwitchEventTriggerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0e33860 _ZNK21TagSwitchEventTrigger6isTypeEPK8TypeInfo
// 0x0e33990 _ZNK21TagSwitchEventTrigger8typeInfoEv
// 0x0e339b0 _ZN21TagSwitchEventTrigger12registerSelfEv
// 0x0e33a60 _Z6lockAsI21TagSwitchEventTrigger11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0e33b90 _ZN21TagSwitchEventTrigger14staticTypeInfoEv
// 0x0e353b0 _ZNSt3__120__shared_ptr_emplaceI21TagSwitchEventTriggerNS_9allocatorIS1_EEED2Ev
// 0x0e353e0 _ZNSt3__120__shared_ptr_emplaceI21TagSwitchEventTriggerNS_9allocatorIS1_EEED0Ev
// 0x0e35420 _ZNSt3__120__shared_ptr_emplaceI21TagSwitchEventTriggerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0e35430 _ZNSt3__120__shared_ptr_emplaceI21TagSwitchEventTriggerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct TagSwitchEventTrigger final : Type_1cab3e8 {
    TagSwitchEventTrigger();
    explicit TagSwitchEventTrigger(const ActorInit& init);
    TYPE_INFO(TagSwitchEventTrigger, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~TagSwitchEventTrigger() override;
    char _b0[0x200];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::TagSwitchEventTrigger, TagSwitchEventTrigger>(const std::shared_ptr<Scene>&, const ActorParam*);

TagSwitchEventTrigger::TagSwitchEventTrigger() {}
DEFINE_REGISTER_SELF(TagSwitchEventTrigger)
