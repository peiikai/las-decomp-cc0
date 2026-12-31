// 0x0c9fce0 _ZNK12Type_1cb9b486isTypeEPK8TypeInfo
// 0x0c9fe70 _ZNK12Type_1cb9b488typeInfoEv
// 0x0c9fed0 _ZN12Type_1cb9b4812registerSelfEv
// 0x0ca0e60 _Z6lockAsI12Type_1cb9b4811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9b48 : Type_1cab3e8 {
    Type_1cb9b48();
    TYPE_INFO(Type_1cb9b48, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9b48, NoList)
};

Type_1cb9b48::Type_1cb9b48() {}
