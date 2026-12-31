// 0x0e265f0 _ZNK12Type_1cb27c86isTypeEPK8TypeInfo
// 0x0e26780 _ZNK12Type_1cb27c88typeInfoEv
// 0x0e267e0 _ZN12Type_1cb27c812registerSelfEv
// 0x0e268c0 _Z6lockAsI12Type_1cb27c811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb27c8 : Type_1cab3e8 {
    Type_1cb27c8();
    TYPE_INFO(Type_1cb27c8, Type_1cab3e8);
    REGISTER_SELF(Type_1cb27c8, NoList)
};

Type_1cb27c8::Type_1cb27c8() {}
