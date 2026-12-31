// 0x077efb0 _ZNK12Type_1cb16706isTypeEPK8TypeInfo
// 0x077f130 _ZNK12Type_1cb16708typeInfoEv
// 0x077f150 _ZN12Type_1cb167012registerSelfEv
// 0x077faf0 _Z6lockAsI12Type_1cb167011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x077fc20 _ZNSt3__110shared_ptrI12Type_1cb1670ED2Ev
// 0x077fc80 _ZN12Type_1cb167014staticTypeInfoEv
// 0x0783100 _ZNK15DerivedTypeInfoI12Type_1cb1670E9isDerivedEPK8TypeInfo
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

struct Type_1cb1670 : Type_1cab400 {
    Type_1cb1670();
    TYPE_INFO(Type_1cb1670, Type_1cab400);
    REGISTER_SELF(Type_1cb1670, NoList)
};

Type_1cb1670::Type_1cb1670() {}
