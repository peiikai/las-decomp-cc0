// 0x00edc10 _ZNK15DerivedTypeInfoI12Type_1cab3f8E9isDerivedEPK8TypeInfo
// 0x012fd10 _ZNK12Type_1cab3f86isTypeEPK8TypeInfo
// 0x012fe50 _ZNK12Type_1cab3f88typeInfoEv
// 0x012feb0 _ZN12Type_1cab3f812registerSelfEv
// 0x0130970 _Z6lockAsI12Type_1cab3f811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0130ad0 _ZN10UpdateList3addI12Type_1cab3f8EEvRKNSt3__110shared_ptrIT_EE
// 0x0130c60 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cab3f8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0130cd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cab3f8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0130d40 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cab3f8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0130da0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cab3f8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0130de0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cab3f8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0130e40 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cab3f8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0130ea0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cab3f8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab3f8 : Type_1cab328 {
    Type_1cab3f8();
    TYPE_INFO(Type_1cab3f8, Type_1cab328);
    REGISTER_SELF(Type_1cab3f8, InUpdateList)
    virtual void _v16() = 0;
    virtual void _v17() = 0;
    virtual void _v18() = 0;
    virtual void _v19() = 0;
    virtual void _v20() = 0;
    virtual void _v21() = 0;
    virtual void _v22() = 0;
    virtual void _v23() = 0;
    virtual void _v24() = 0;
    virtual void _v25() = 0;
    virtual void _v26() = 0;
    virtual void _v27() = 0;
    virtual void update() = 0;
};

Type_1cab3f8::Type_1cab3f8() {}
