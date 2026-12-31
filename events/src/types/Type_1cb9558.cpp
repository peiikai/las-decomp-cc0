// 0x0c08b70 _ZNK12Type_1cb95586isTypeEPK8TypeInfo
// 0x0c08d00 _ZNK12Type_1cb95588typeInfoEv
// 0x0c08d60 _ZN12Type_1cb955812registerSelfEv
// 0x0c092a0 _Z6lockAsI12Type_1cb955811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9558 : Type_1cab3e8 {
    Type_1cb9558();
    TYPE_INFO(Type_1cb9558, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9558, NoList)
};

Type_1cb9558::Type_1cb9558() {}
