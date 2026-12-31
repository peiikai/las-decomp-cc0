// 0x0bf0430 _ZNK12Type_1cb94386isTypeEPK8TypeInfo
// 0x0bf05c0 _ZNK12Type_1cb94388typeInfoEv
// 0x0bf0620 _ZN12Type_1cb943812registerSelfEv
// 0x0bf0a50 _Z6lockAsI12Type_1cb943811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9438 : Type_1cab3e8 {
    Type_1cb9438();
    TYPE_INFO(Type_1cb9438, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9438, NoList)
};

Type_1cb9438::Type_1cb9438() {}
