// 0x013d770 _ZNK12Type_1cace606isTypeEPK8TypeInfo
// 0x013d8f0 _ZNK12Type_1cace608typeInfoEv
// 0x013d910 _ZN12Type_1cace6012registerSelfEv
// 0x013dce0 _Z6lockAsI12Type_1cace6011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x013de10 _ZN10UpdateList3addI12Type_1cace60EEvRKNSt3__110shared_ptrIT_EE
// 0x013df50 _ZNSt3__110shared_ptrI12Type_1cace60ED2Ev
// 0x013dfb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cace60EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x013dfd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cace60EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x013e010 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cace60EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x013e070 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cace60EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x013e0b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cace60EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x013e0c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cace60EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x013e0f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cace60EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x013e140 _ZN12Type_1cace6014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cacb90 : Type_1cab348 {
    Type_1cacb90();
    TYPE_INFO(Type_1cacb90, Type_1cab348);
};

struct Type_1cace60 : Type_1cacb90 {
    Type_1cace60();
    TYPE_INFO(Type_1cace60, Type_1cacb90);
    REGISTER_SELF(Type_1cace60, InUpdateList)
    virtual void _v16() = 0;
    virtual void _v17() = 0;
    virtual void _v18() = 0;
    virtual void update() = 0;
};

Type_1cace60::Type_1cace60() {}
