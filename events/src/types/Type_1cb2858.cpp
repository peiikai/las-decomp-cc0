// 0x0884590 _ZNK12Type_1cb28586isTypeEPK8TypeInfo
// 0x0884780 _ZNK12Type_1cb28588typeInfoEv
// 0x08847e0 _ZN12Type_1cb285812registerSelfEv
// 0x0886390 _Z6lockAsI12Type_1cb285811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x08864f0 _ZN10UpdateList3addI12Type_1cb2858EEvRKNSt3__110shared_ptrIT_EE
// 0x0886680 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb2858EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x08866f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb2858EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0886760 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb2858EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x08867c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb2858EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0886800 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb2858EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0886860 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb2858EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x08868c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb2858EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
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

struct Type_1cb2858 : Type_1cacb90 {
    Type_1cb2858();
    TYPE_INFO(Type_1cb2858, Type_1cacb90);
    REGISTER_SELF(Type_1cb2858, InUpdateList)
    virtual void _v16() = 0;
    virtual void _v17() = 0;
    virtual void _v18() = 0;
    virtual void update() = 0;
};

Type_1cb2858::Type_1cb2858() {}
