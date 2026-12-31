// 0x088cc20 _ZNSt3__110shared_ptrI12Type_1cb28d8ED2Ev
// 0x088cf80 _ZNK12Type_1cb28d86isTypeEPK8TypeInfo
// 0x088d150 _ZNK12Type_1cb28d88typeInfoEv
// 0x088d170 _ZN12Type_1cb28d812registerSelfEv
// 0x088e180 _Z6lockAsI12Type_1cb28d811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x088e2b0 _ZN10UpdateList3addI12Type_1cb28d8EEvRKNSt3__110shared_ptrIT_EE
// 0x088e3f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb28d8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x088e410 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb28d8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x088e450 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb28d8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x088e4b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb28d8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x088e4f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb28d8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x088e500 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb28d8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x088e530 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cb28d8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x088e580 _ZN12Type_1cb28d814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb28b8 : Type_1cab3e8 {
    Type_1cb28b8();
    TYPE_INFO(Type_1cb28b8, Type_1cab3e8);
};

struct Type_1cb28a8 : Type_1cb28b8 {
    Type_1cb28a8();
    TYPE_INFO(Type_1cb28a8, Type_1cb28b8);
};

struct Type_1cb28d8 : Type_1cb28a8 {
    Type_1cb28d8();
    TYPE_INFO(Type_1cb28d8, Type_1cb28a8);
    REGISTER_SELF(Type_1cb28d8, InUpdateList)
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
    virtual void _v37() = 0;
    virtual void _v38() = 0;
    virtual void _v39() = 0;
    virtual void _v40() = 0;
    virtual void _v41() = 0;
    virtual void _v42() = 0;
    virtual void update() = 0;
};

Type_1cb28d8::Type_1cb28d8() {}
