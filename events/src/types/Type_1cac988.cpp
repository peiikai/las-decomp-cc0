// 0x00b64d0 _ZNK12Type_1cac9886isTypeEPK8TypeInfo
// 0x00b6660 _ZNK12Type_1cac9888typeInfoEv
// 0x00b66c0 _ZN12Type_1cac98812registerSelfEv
// 0x00b67d0 _Z6lockAsI12Type_1cac98811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cac988 : Type_1cab3e8 {
    Type_1cac988();
    TYPE_INFO(Type_1cac988, Type_1cab3e8);
    REGISTER_SELF(Type_1cac988, NoList)
};

Type_1cac988::Type_1cac988() {}
