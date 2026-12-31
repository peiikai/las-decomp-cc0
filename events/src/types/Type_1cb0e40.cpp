// 0x069a270 _ZNK12Type_1cb0e406isTypeEPK8TypeInfo
// 0x069a3f0 _ZNK12Type_1cb0e408typeInfoEv
// 0x069a410 _ZN12Type_1cb0e4012registerSelfEv
// 0x069adb0 _Z6lockAsI12Type_1cb0e4011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x069aee0 _ZNSt3__110shared_ptrI12Type_1cb0e40ED2Ev
// 0x069af40 _ZN12Type_1cb0e4014staticTypeInfoEv
// 0x069c660 _ZNK15DerivedTypeInfoI12Type_1cb0e40E9isDerivedEPK8TypeInfo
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

struct Type_1cb0e40 : Type_1cab400 {
    Type_1cb0e40();
    TYPE_INFO(Type_1cb0e40, Type_1cab400);
    REGISTER_SELF(Type_1cb0e40, NoList)
};

Type_1cb0e40::Type_1cb0e40() {}
