// 0x0e0fd40 _Z11createActorIL9ActorKind544E31TagChangeEnvironmentLampCheckerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0e0fe80 _ZN12ActorFactory6createI31TagChangeEnvironmentLampCheckerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0e102b0 _ZNSt3__110shared_ptrI31TagChangeEnvironmentLampCheckerED2Ev
// 0x0e10310 _Z9makeActorI31TagChangeEnvironmentLampCheckerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0e10b00 _ZNK31TagChangeEnvironmentLampChecker6isTypeEPK8TypeInfo
// 0x0e10c30 _ZNK31TagChangeEnvironmentLampChecker8typeInfoEv
// 0x0e10c50 _ZN31TagChangeEnvironmentLampChecker12registerSelfEv
// 0x0e11530 _Z6lockAsI31TagChangeEnvironmentLampChecker11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0e11660 _ZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNSt3__110shared_ptrIT_EE
// 0x0e117a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0e117c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0e11800 _ZNKSt3__110__function6__funcIZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0e11860 _ZNKSt3__110__function6__funcIZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0e118a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0e118b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0e118e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI31TagChangeEnvironmentLampCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0e11930 _ZN31TagChangeEnvironmentLampChecker14staticTypeInfoEv
// 0x0e126a0 _ZNSt3__120__shared_ptr_emplaceI31TagChangeEnvironmentLampCheckerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0e126b0 _ZNSt3__120__shared_ptr_emplaceI31TagChangeEnvironmentLampCheckerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0e13450 _ZNK15DerivedTypeInfoI31TagChangeEnvironmentLampCheckerE9isDerivedEPK8TypeInfo
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct TagChangeEnvironmentLampChecker : Type_1cab3e8 {
    TagChangeEnvironmentLampChecker();
    explicit TagChangeEnvironmentLampChecker(const ActorInit& init);
    TYPE_INFO(TagChangeEnvironmentLampChecker, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~TagChangeEnvironmentLampChecker() override;
    virtual void _v16();
    virtual void _v17();
    virtual void _v18();
    virtual void _v19();
    virtual void _v20();
    virtual void _v21();
    virtual void _v22();
    virtual void _v23();
    virtual void _v24();
    virtual void _v25();
    virtual void _v26();
    virtual void _v27();
    virtual void _v28();
    virtual void _v29();
    virtual void _v30();
    virtual void _v31();
    virtual void _v32();
    virtual void _v33();
    virtual void _v34();
    virtual void _v35();
    virtual void _v36();
    virtual void _v37();
    virtual void update();
    char _b0[0x220];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::TagChangeEnvironmentLampChecker, TagChangeEnvironmentLampChecker>(const std::shared_ptr<Scene>&, const ActorParam*);

TagChangeEnvironmentLampChecker::TagChangeEnvironmentLampChecker() {}
DEFINE_REGISTER_SELF(TagChangeEnvironmentLampChecker)
