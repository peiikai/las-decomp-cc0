// 0x0664140 _ZNK12Type_1cb0d706isTypeEPK8TypeInfo
// 0x06642c0 _ZNK12Type_1cb0d708typeInfoEv
// 0x06642e0 _ZN12Type_1cb0d7012registerSelfEv
// 0x0664c80 _Z6lockAsI12Type_1cb0d7011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0664db0 _ZNSt3__110shared_ptrI12Type_1cb0d70ED2Ev
// 0x0664e10 _ZN12Type_1cb0d7014staticTypeInfoEv
// 0x0668880 _ZNK15DerivedTypeInfoI12Type_1cb0d70E9isDerivedEPK8TypeInfo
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

struct Type_1cb0d70 : Type_1cab400 {
    Type_1cb0d70();
    TYPE_INFO(Type_1cb0d70, Type_1cab400);
    REGISTER_SELF(Type_1cb0d70, NoList)
};

Type_1cb0d70::Type_1cb0d70() {}
