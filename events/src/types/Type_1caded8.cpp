// 0x007b9b0 _ZNK15DerivedTypeInfoI12Type_1cab400E9isDerivedEPK8TypeInfo
// 0x015b6c0 _ZNK12Type_1caded86isTypeEPK8TypeInfo
// 0x015b840 _ZNK12Type_1caded88typeInfoEv
// 0x015b860 _ZN12Type_1caded812registerSelfEv
// 0x015c780 _Z6lockAsI12Type_1caded811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x015c8b0 _ZNSt3__110shared_ptrI12Type_1caded8ED2Ev
// 0x015c910 _ZN12Type_1caded814staticTypeInfoEv
// 0x0162230 _ZNK15DerivedTypeInfoI12Type_1caded8E9isDerivedEPK8TypeInfo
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

struct Type_1caded8 : Type_1cab400 {
    Type_1caded8();
    TYPE_INFO(Type_1caded8, Type_1cab400);
    REGISTER_SELF(Type_1caded8, NoList)
};

Type_1caded8::Type_1caded8() {}
