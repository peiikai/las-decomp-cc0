// 0x088b830 _ZNK15DerivedTypeInfoI12Type_1cb28b8E9isDerivedEPK8TypeInfo
// 0x08b7250 _ZNK12Type_1cb28b86isTypeEPK8TypeInfo
// 0x08b73e0 _ZNK12Type_1cb28b88typeInfoEv
// 0x08b7440 _ZN12Type_1cb28b812registerSelfEv
// 0x08b9bd0 _Z6lockAsI12Type_1cb28b811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb28b8 : Type_1cab3e8 {
    Type_1cb28b8();
    TYPE_INFO(Type_1cb28b8, Type_1cab3e8);
    REGISTER_SELF(Type_1cb28b8, NoList)
};

Type_1cb28b8::Type_1cb28b8() {}
