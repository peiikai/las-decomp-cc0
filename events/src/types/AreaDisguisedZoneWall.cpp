// 0x0059cd0 _Z11createActorIL9ActorKind622E21AreaDisguisedZoneWallENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0059e00 _ZN12ActorFactory6createI21AreaDisguisedZoneWallEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x005a2b0 _Z9makeActorI21AreaDisguisedZoneWallENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x005afb0 _ZNK21AreaDisguisedZoneWall6isTypeEPK8TypeInfo
// 0x005b200 _ZNK21AreaDisguisedZoneWall8typeInfoEv
// 0x005b260 _ZN21AreaDisguisedZoneWall12registerSelfEv
// 0x005b390 _Z6lockAsI21AreaDisguisedZoneWall11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x005b4f0 _ZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNSt3__110shared_ptrIT_EE
// 0x005b650 _ZNSt3__110__function6__funcIZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x005b6c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x005b730 _ZNKSt3__110__function6__funcIZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x005b790 _ZNKSt3__110__function6__funcIZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x005b7d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x005b830 _ZNSt3__110__function6__funcIZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x005b890 _ZNSt3__110__function6__funcIZN10UpdateList3addI21AreaDisguisedZoneWallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x005da00 _ZNSt3__120__shared_ptr_emplaceI21AreaDisguisedZoneWallNS_9allocatorIS1_EEED2Ev
// 0x005da30 _ZNSt3__120__shared_ptr_emplaceI21AreaDisguisedZoneWallNS_9allocatorIS1_EEED0Ev
// 0x005da70 _ZNSt3__120__shared_ptr_emplaceI21AreaDisguisedZoneWallNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x005da80 _ZNSt3__120__shared_ptr_emplaceI21AreaDisguisedZoneWallNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab640 : Type_1cab3e8 {
    Type_1cab640();
    TYPE_INFO(Type_1cab640, Type_1cab3e8);
};

struct Type_1cab630 : Type_1cab640 {
    Type_1cab630();
    TYPE_INFO(Type_1cab630, Type_1cab640);
};

struct AreaDisguisedZoneWall final : Type_1cab630 {
    AreaDisguisedZoneWall();
    explicit AreaDisguisedZoneWall(const ActorInit& init);
    TYPE_INFO(AreaDisguisedZoneWall, Type_1cab630);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~AreaDisguisedZoneWall() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x2f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaDisguisedZoneWall, AreaDisguisedZoneWall>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaDisguisedZoneWall::AreaDisguisedZoneWall() {}
DEFINE_REGISTER_SELF(AreaDisguisedZoneWall)
