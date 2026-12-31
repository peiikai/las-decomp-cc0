// 0x10596a0 _ZNK12Type_1cc1ae06isTypeEPK8TypeInfo
// 0x1059830 _ZNK12Type_1cc1ae08typeInfoEv
// 0x1059890 _ZN12Type_1cc1ae012registerSelfEv
// 0x105a070 _Z6lockAsI12Type_1cc1ae011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x105a1d0 _ZN10UpdateList3addI12Type_1cc1ae0EEvRKNSt3__110shared_ptrIT_EE
// 0x105a360 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cc1ae0EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x105a3d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cc1ae0EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x105a440 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cc1ae0EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x105a4a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cc1ae0EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x105a4e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cc1ae0EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x105a540 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cc1ae0EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x105a5a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cc1ae0EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab358 : Type_1cab328 {
    Type_1cab358();
    TYPE_INFO(Type_1cab358, Type_1cab328);
};

struct Type_1cc1ae0 : Type_1cab358 {
    Type_1cc1ae0();
    TYPE_INFO(Type_1cc1ae0, Type_1cab358);
    REGISTER_SELF(Type_1cc1ae0, InUpdateList)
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
    virtual void update() = 0;
};

Type_1cc1ae0::Type_1cc1ae0() {}
