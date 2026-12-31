// 0x0362eb0 _ZNK12Type_1caf1386isTypeEPK8TypeInfo
// 0x0362ec0 _ZNK12Type_1caf1388typeInfoEv
// 0x0362f20 _ZN12Type_1caf13812registerSelfEv
// 0x03638c0 _Z6lockAsI12Type_1caf13811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0363a20 _ZNSt3__110shared_ptrI12Type_1caf138ED2Ev
// 0x0363a80 _ZN12Type_1caf1389checkTypeEPK8TypeInfo
// 0x03695e0 _ZNK15DerivedTypeInfoI12Type_1caf138E9isDerivedEPK8TypeInfo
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

struct Type_1caf138 : Type_1cab400 {
    Type_1caf138();
    TYPE_INFO(Type_1caf138, Type_1cab400);
    REGISTER_SELF(Type_1caf138, NoList)
};

Type_1caf138::Type_1caf138() {}
