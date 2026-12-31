// 0x0ce9660 _ZNK12Type_1cbada86isTypeEPK8TypeInfo
// 0x0ce9790 _ZNK12Type_1cbada88typeInfoEv
// 0x0ce97b0 _ZN12Type_1cbada812registerSelfEv
// 0x0ce9f00 _Z6lockAsI12Type_1cbada811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cea030 _ZN10UpdateList3addI12Type_1cbada8EEvRKNSt3__110shared_ptrIT_EE
// 0x0cea170 _ZNSt3__110shared_ptrI12Type_1cbada8ED2Ev
// 0x0cea1d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbada8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0cea1f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbada8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0cea230 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbada8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0cea290 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbada8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0cea2d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbada8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0cea2e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbada8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0cea310 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbada8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0cea360 _ZN12Type_1cbada814staticTypeInfoEv
// 0x0cece60 _ZNK15DerivedTypeInfoI12Type_1cbada8E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cbada8 : Type_1cab3e8 {
    Type_1cbada8();
    TYPE_INFO(Type_1cbada8, Type_1cab3e8);
    REGISTER_SELF(Type_1cbada8, InUpdateList)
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
    virtual void _v28() = 0;
    virtual void _v29() = 0;
    virtual void _v30() = 0;
    virtual void _v31() = 0;
    virtual void _v32() = 0;
    virtual void _v33() = 0;
    virtual void _v34() = 0;
    virtual void _v35() = 0;
    virtual void _v36() = 0;
    virtual void update() = 0;
};

Type_1cbada8::Type_1cbada8() {}
