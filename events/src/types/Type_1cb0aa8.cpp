// 0x0631970 _ZNK15DerivedTypeInfoI12Type_1cb0aa8E9isDerivedEPK8TypeInfo
// 0x06319c0 _ZN12Type_1cb0aa814staticTypeInfoEv
// 0x06353f0 _ZNK12Type_1cb0aa86isTypeEPK8TypeInfo
// 0x0635570 _ZNK12Type_1cb0aa88typeInfoEv
// 0x0635590 _ZN12Type_1cb0aa812registerSelfEv
// 0x0635640 _Z6lockAsI12Type_1cb0aa811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0635770 _ZNSt3__110shared_ptrI12Type_1cb0aa8ED2Ev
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

struct Type_1cb0aa8 : Type_1cab400 {
    Type_1cb0aa8();
    TYPE_INFO(Type_1cb0aa8, Type_1cab400);
    REGISTER_SELF(Type_1cb0aa8, NoList)
};

Type_1cb0aa8::Type_1cb0aa8() {}
