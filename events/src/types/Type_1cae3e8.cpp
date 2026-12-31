// 0x01d2d90 _ZNK12Type_1cae3e86isTypeEPK8TypeInfo
// 0x01d2da0 _ZNK12Type_1cae3e88typeInfoEv
// 0x01d2e00 _ZN12Type_1cae3e812registerSelfEv
// 0x01d37a0 _Z6lockAsI12Type_1cae3e811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01d3900 _ZNSt3__110shared_ptrI12Type_1cae3e8ED2Ev
// 0x01d3960 _ZN12Type_1cae3e89checkTypeEPK8TypeInfo
// 0x01d7aa0 _ZNK15DerivedTypeInfoI12Type_1cae3e8E9isDerivedEPK8TypeInfo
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

struct Type_1cae3e8 : Type_1cab400 {
    Type_1cae3e8();
    TYPE_INFO(Type_1cae3e8, Type_1cab400);
    REGISTER_SELF(Type_1cae3e8, NoList)
};

Type_1cae3e8::Type_1cae3e8() {}
