// 0x0cf23a0 _ZNK15DerivedTypeInfoI12Type_1cbadf8E9isDerivedEPK8TypeInfo
// 0x0cf23f0 _ZN12Type_1cbadf814staticTypeInfoEv
// 0x0cfdca0 _ZNK12Type_1cbadf86isTypeEPK8TypeInfo
// 0x0cfde20 _ZNK12Type_1cbadf88typeInfoEv
// 0x0cfde40 _ZN12Type_1cbadf812registerSelfEv
// 0x0cfdef0 _Z6lockAsI12Type_1cbadf811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cfe020 _ZNSt3__110shared_ptrI12Type_1cbadf8ED2Ev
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

struct Type_1cbadf8 : Type_1cab400 {
    Type_1cbadf8();
    TYPE_INFO(Type_1cbadf8, Type_1cab400);
    REGISTER_SELF(Type_1cbadf8, NoList)
};

Type_1cbadf8::Type_1cbadf8() {}
