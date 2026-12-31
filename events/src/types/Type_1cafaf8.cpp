// 0x0456240 _ZNK12Type_1cafaf86isTypeEPK8TypeInfo
// 0x04563c0 _ZNK12Type_1cafaf88typeInfoEv
// 0x04563e0 _ZN12Type_1cafaf812registerSelfEv
// 0x0456d80 _Z6lockAsI12Type_1cafaf811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0456eb0 _ZNSt3__110shared_ptrI12Type_1cafaf8ED2Ev
// 0x0456f10 _ZN12Type_1cafaf814staticTypeInfoEv
// 0x045a460 _ZNK15DerivedTypeInfoI12Type_1cafaf8E9isDerivedEPK8TypeInfo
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

struct Type_1cafaf8 : Type_1cab400 {
    Type_1cafaf8();
    TYPE_INFO(Type_1cafaf8, Type_1cab400);
    REGISTER_SELF(Type_1cafaf8, NoList)
};

Type_1cafaf8::Type_1cafaf8() {}
