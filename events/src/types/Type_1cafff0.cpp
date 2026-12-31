// 0x052caf0 _ZNK12Type_1cafff06isTypeEPK8TypeInfo
// 0x052cb00 _ZNK12Type_1cafff08typeInfoEv
// 0x052cb60 _ZN12Type_1cafff012registerSelfEv
// 0x052d500 _Z6lockAsI12Type_1cafff011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x052d660 _ZNSt3__110shared_ptrI12Type_1cafff0ED2Ev
// 0x052d6c0 _ZN12Type_1cafff09checkTypeEPK8TypeInfo
// 0x0536410 _ZNK15DerivedTypeInfoI12Type_1cafff0E9isDerivedEPK8TypeInfo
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

struct Type_1cafff0 : Type_1cab400 {
    Type_1cafff0();
    TYPE_INFO(Type_1cafff0, Type_1cab400);
    REGISTER_SELF(Type_1cafff0, NoList)
};

Type_1cafff0::Type_1cafff0() {}
