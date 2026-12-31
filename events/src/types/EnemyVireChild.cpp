// 0x076e5e0 _ZN14EnemyVireChild14staticTypeInfoEv
// 0x076e630 _ZNSt3__110shared_ptrI14EnemyVireChildED2Ev
// 0x076e690 _ZNK15DerivedTypeInfoI12Type_1cb1630E9isDerivedEPK8TypeInfo
// 0x076e6e0 _ZN12Type_1cb163014staticTypeInfoEv
// 0x0771920 _Z11createActorIL9ActorKind465E14EnemyVireChildENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0771a60 _ZN12ActorFactory6createI14EnemyVireChildEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0771e90 _Z9makeActorI14EnemyVireChildENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0771f30 _ZNSt3__110shared_ptrI14EnemyVireChildE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x07756b0 _ZNK14EnemyVireChild6isTypeEPK8TypeInfo
// 0x0775700 _ZNK14EnemyVireChild8typeInfoEv
// 0x0775720 _ZN14EnemyVireChild12registerSelfEv
// 0x0775800 _Z6lockAsI14EnemyVireChild11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0775930 _ZN10UpdateList3addI14EnemyVireChildEEvRKNSt3__110shared_ptrIT_EE
// 0x0775a70 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyVireChildEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0775a90 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyVireChildEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0775ad0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyVireChildEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0775b30 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyVireChildEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0775b70 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyVireChildEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0775b80 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyVireChildEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0775bb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyVireChildEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0777380 _ZN12Type_1cb16309checkTypeEPK8TypeInfo
// 0x077da00 _ZNSt3__120__shared_ptr_emplaceI14EnemyVireChildNS_9allocatorIS1_EEED2Ev
// 0x077da30 _ZNSt3__120__shared_ptr_emplaceI14EnemyVireChildNS_9allocatorIS1_EEED0Ev
// 0x077da70 _ZNSt3__120__shared_ptr_emplaceI14EnemyVireChildNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x077da80 _ZNSt3__120__shared_ptr_emplaceI14EnemyVireChildNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cb1640 : Type_1cab400 {
    Type_1cb1640();
    TYPE_INFO(Type_1cb1640, Type_1cab400);
};

struct Type_1cb1630 : Type_1cb1640 {
    Type_1cb1630() {}
    TYPE_INFO(Type_1cb1630, Type_1cb1640);
};

struct EnemyVireChild : Type_1cb1630 {
    EnemyVireChild();
    explicit EnemyVireChild(const ActorInit& init);  // 0x0772060
    TYPE_INFO(EnemyVireChild, Type_1cb1630);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyVireChild() override;
    void update();
    char _b0[0x1630];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyVireChild, EnemyVireChild>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyVireChild::EnemyVireChild() {}
DEFINE_REGISTER_SELF(EnemyVireChild)
