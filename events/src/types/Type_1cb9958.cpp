// 0x0c65950 _ZNK12Type_1cb99586isTypeEPK8TypeInfo
// 0x0c65ae0 _ZNK12Type_1cb99588typeInfoEv
// 0x0c65b40 _ZN12Type_1cb995812registerSelfEv
// 0x0c66080 _Z6lockAsI12Type_1cb995811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9958 : Type_1cab3e8 {
    Type_1cb9958();
    TYPE_INFO(Type_1cb9958, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9958, NoList)
};

Type_1cb9958::Type_1cb9958() {}
