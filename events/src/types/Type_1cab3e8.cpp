// 0x001e2e0 _ZNK12Type_1cab3e86isTypeEPK8TypeInfo
// 0x001e420 _ZNK12Type_1cab3e88typeInfoEv
// 0x001e480 _ZN12Type_1cab3e812registerSelfEv
// 0x0022330 _Z6lockAsI12Type_1cab3e811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0029e10 _ZNK15DerivedTypeInfoI12Type_1cab3e8E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
    REGISTER_SELF(Type_1cab3e8, NoList)
};

Type_1cab3e8::Type_1cab3e8() {}
