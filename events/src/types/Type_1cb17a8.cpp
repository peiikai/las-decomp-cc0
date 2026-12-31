// 0x0796140 _ZNK12Type_1cb17a86isTypeEPK8TypeInfo
// 0x0796150 _ZNK12Type_1cb17a88typeInfoEv
// 0x07961b0 _ZN12Type_1cb17a812registerSelfEv
// 0x0796b50 _Z6lockAsI12Type_1cb17a811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0796cb0 _ZNSt3__110shared_ptrI12Type_1cb17a8ED2Ev
// 0x0796d10 _ZN12Type_1cb17a89checkTypeEPK8TypeInfo
// 0x079ca30 _ZNK15DerivedTypeInfoI12Type_1cb17a8E9isDerivedEPK8TypeInfo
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

struct Type_1cb17a8 : Type_1cab400 {
    Type_1cb17a8();
    TYPE_INFO(Type_1cb17a8, Type_1cab400);
    REGISTER_SELF(Type_1cb17a8, NoList)
};

Type_1cb17a8::Type_1cb17a8() {}
