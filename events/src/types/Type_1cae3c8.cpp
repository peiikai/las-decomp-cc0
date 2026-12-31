// 0x01cb3d0 _ZNK15DerivedTypeInfoI12Type_1cae3c8E9isDerivedEPK8TypeInfo
// 0x01cb420 _ZN12Type_1cae3c814staticTypeInfoEv
// 0x01cffe0 _ZNK12Type_1cae3c86isTypeEPK8TypeInfo
// 0x01d0160 _ZNK12Type_1cae3c88typeInfoEv
// 0x01d0180 _ZN12Type_1cae3c812registerSelfEv
// 0x01d0230 _Z6lockAsI12Type_1cae3c811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01d0360 _ZNSt3__110shared_ptrI12Type_1cae3c8ED2Ev
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cae3c8 : Type_1cab400 {
    Type_1cae3c8();
    TYPE_INFO(Type_1cae3c8, Type_1cab400);
    REGISTER_SELF(Type_1cae3c8, NoList)
};

Type_1cae3c8::Type_1cae3c8() {}
