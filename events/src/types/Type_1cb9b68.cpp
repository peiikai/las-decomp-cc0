// 0x0caee50 _ZNK12Type_1cb9b686isTypeEPK8TypeInfo
// 0x0caefe0 _ZNK12Type_1cb9b688typeInfoEv
// 0x0caf040 _ZN12Type_1cb9b6812registerSelfEv
// 0x0caf6c0 _Z6lockAsI12Type_1cb9b6811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9b68 : Type_1cab3e8 {
    Type_1cb9b68();
    TYPE_INFO(Type_1cb9b68, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9b68, NoList)
};

Type_1cb9b68::Type_1cb9b68() {}
