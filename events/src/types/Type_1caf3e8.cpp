// 0x0b9ef30 _ZNK12Type_1caf3e86isTypeEPK8TypeInfo
// 0x0b9f0c0 _ZNK12Type_1caf3e88typeInfoEv
// 0x0b9f120 _ZN12Type_1caf3e812registerSelfEv
// 0x0b9f460 _Z6lockAsI12Type_1caf3e811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1caf3e8 : Type_1cab3e8 {
    Type_1caf3e8();
    TYPE_INFO(Type_1caf3e8, Type_1cab3e8);
    REGISTER_SELF(Type_1caf3e8, NoList)
};

Type_1caf3e8::Type_1caf3e8() {}
