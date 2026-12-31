// 0x00379d0 _Z11createActorIL9ActorKind460E11AreaAntlionENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0037b10 _ZN12ActorFactory6createI11AreaAntlionEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0037f40 _ZNSt3__110shared_ptrI11AreaAntlionED2Ev
// 0x0037fa0 _Z9makeActorI11AreaAntlionENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0038040 _ZNSt3__110shared_ptrI11AreaAntlionE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0039200 _ZNK11AreaAntlion6isTypeEPK8TypeInfo
// 0x0039330 _ZNK11AreaAntlion8typeInfoEv
// 0x0039350 _ZN11AreaAntlion12registerSelfEv
// 0x00396a0 _Z6lockAsI11AreaAntlion11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x00397d0 _ZN10UpdateList3addI11AreaAntlionEEvRKNSt3__110shared_ptrIT_EE
// 0x00398e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11AreaAntlionEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0039900 _ZNSt3__110__function6__funcIZN10UpdateList3addI11AreaAntlionEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0039940 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11AreaAntlionEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x00399a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11AreaAntlionEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x00399e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11AreaAntlionEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x00399f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11AreaAntlionEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0039a20 _ZNSt3__110__function6__funcIZN10UpdateList3addI11AreaAntlionEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x003b070 _ZN11AreaAntlion14staticTypeInfoEv
// 0x0040ab0 _ZNSt3__120__shared_ptr_emplaceI11AreaAntlionNS_9allocatorIS1_EEED2Ev
// 0x0040ae0 _ZNSt3__120__shared_ptr_emplaceI11AreaAntlionNS_9allocatorIS1_EEED0Ev
// 0x0040b20 _ZNSt3__120__shared_ptr_emplaceI11AreaAntlionNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0040b30 _ZNSt3__120__shared_ptr_emplaceI11AreaAntlionNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct AreaAntlion final : Type_1cab3e8 {
    AreaAntlion();
    explicit AreaAntlion(const ActorInit& init);  // 0x0038170
    TYPE_INFO(AreaAntlion, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~AreaAntlion() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x270];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaAntlion, AreaAntlion>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaAntlion::AreaAntlion() {}
DEFINE_REGISTER_SELF(AreaAntlion)
