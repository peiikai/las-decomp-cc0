// 0x00da2c0 _ZNK12Type_1cacb906isTypeEPK8TypeInfo
// 0x00da450 _ZNK12Type_1cacb908typeInfoEv
// 0x00da4b0 _ZN12Type_1cacb9012registerSelfEv
// 0x00dba00 _Z6lockAsI12Type_1cacb9011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x00dc460 _ZN10UpdateList3addI12Type_1cacb90EEvRKNSt3__110shared_ptrIT_EE
// 0x00dc5f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cacb90EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x00dc660 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cacb90EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x00dc6d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cacb90EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x00dc730 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cacb90EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x00dc770 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cacb90EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x00dc7d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cacb90EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x00dc830 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cacb90EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x013e190 _ZNK15DerivedTypeInfoI12Type_1cacb90E9isDerivedEPK8TypeInfo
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
    REGISTER_SELF(Type_1cacb90, InUpdateList)
    virtual void _v16() = 0;
    virtual void _v17() = 0;
    virtual void _v18() = 0;
    virtual void update() = 0;
};

Type_1cacb90::Type_1cacb90() {}
