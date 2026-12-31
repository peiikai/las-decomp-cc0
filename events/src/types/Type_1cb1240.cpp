// 0x06e6600 _ZNK15DerivedTypeInfoI12Type_1cb1240E9isDerivedEPK8TypeInfo
// 0x06e6650 _ZN12Type_1cb124014staticTypeInfoEv
// 0x06ee4b0 _ZNK12Type_1cb12406isTypeEPK8TypeInfo
// 0x06ee630 _ZNK12Type_1cb12408typeInfoEv
// 0x06ee650 _ZN12Type_1cb124012registerSelfEv
// 0x06ee700 _Z6lockAsI12Type_1cb124011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06ee830 _ZNSt3__110shared_ptrI12Type_1cb1240ED2Ev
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

struct Type_1cb1240 : Type_1cab400 {
    Type_1cb1240();
    TYPE_INFO(Type_1cb1240, Type_1cab400);
    REGISTER_SELF(Type_1cb1240, NoList)
};

Type_1cb1240::Type_1cb1240() {}
