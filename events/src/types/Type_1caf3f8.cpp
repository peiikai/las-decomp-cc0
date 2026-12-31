// 0x0c477c0 _ZNK12Type_1caf3f86isTypeEPK8TypeInfo
// 0x0c47950 _ZNK12Type_1caf3f88typeInfoEv
// 0x0c479b0 _ZN12Type_1caf3f812registerSelfEv
// 0x0c47cb0 _Z6lockAsI12Type_1caf3f811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1caf3f8 : Type_1cab3e8 {
    Type_1caf3f8();
    TYPE_INFO(Type_1caf3f8, Type_1cab3e8);
    REGISTER_SELF(Type_1caf3f8, NoList)
};

Type_1caf3f8::Type_1caf3f8() {}
