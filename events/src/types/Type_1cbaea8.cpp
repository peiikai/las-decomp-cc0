// 0x0d48860 _ZNK12Type_1cbaea86isTypeEPK8TypeInfo
// 0x0d48ab0 _ZNK12Type_1cbaea88typeInfoEv
// 0x0d48b10 _ZN12Type_1cbaea812registerSelfEv
// 0x0d48c80 _Z6lockAsI12Type_1cbaea811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0d48de0 _ZN10UpdateList3addI12Type_1cbaea8EEvRKNSt3__110shared_ptrIT_EE
// 0x0d48f70 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbaea8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0d48fe0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbaea8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0d49050 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbaea8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0d490b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbaea8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0d490f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbaea8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0d49150 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbaea8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0d491b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12Type_1cbaea8EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab3a8 : Type_1cab3b8 {
    Type_1cab3a8();
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
};

struct Type_1cbaea8 : Type_1cab3a8 {
    Type_1cbaea8();
    TYPE_INFO(Type_1cbaea8, Type_1cab3a8);
    REGISTER_SELF(Type_1cbaea8, InUpdateList)
    void update();
};

Type_1cbaea8::Type_1cbaea8() {}
