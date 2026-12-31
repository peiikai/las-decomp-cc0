// 0x057dee0 _ZNK15DerivedTypeInfoI12Type_1cb0200E9isDerivedEPK8TypeInfo
// 0x057df70 _ZN12Type_1cb02009checkTypeEPK8TypeInfo
// 0x057fac0 _ZNK12Type_1cb02006isTypeEPK8TypeInfo
// 0x057fad0 _ZNK12Type_1cb02008typeInfoEv
// 0x057fb30 _ZN12Type_1cb020012registerSelfEv
// 0x057fbe0 _Z6lockAsI12Type_1cb020011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x057fd40 _ZNSt3__110shared_ptrI12Type_1cb0200ED2Ev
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

struct Type_1cb0200 : Type_1cab400 {
    Type_1cb0200();
    TYPE_INFO(Type_1cb0200, Type_1cab400);
    REGISTER_SELF(Type_1cb0200, NoList)
};

Type_1cb0200::Type_1cb0200() {}
