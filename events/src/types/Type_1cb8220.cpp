// 0x096e350 _ZNK12Type_1cb82206isTypeEPK8TypeInfo
// 0x096e360 _ZNK12Type_1cb82208typeInfoEv
// 0x096e3c0 _ZN12Type_1cb822012registerSelfEv
// 0x096ed60 _Z6lockAsI12Type_1cb822011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x096eec0 _ZNSt3__110shared_ptrI12Type_1cb8220ED2Ev
// 0x096ef20 _ZN12Type_1cb82209checkTypeEPK8TypeInfo
// 0x0976500 _ZNK15DerivedTypeInfoI12Type_1cb8220E9isDerivedEPK8TypeInfo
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

struct Type_1cb8220 : Type_1cab400 {
    Type_1cb8220();
    TYPE_INFO(Type_1cb8220, Type_1cab400);
    REGISTER_SELF(Type_1cb8220, NoList)
};

Type_1cb8220::Type_1cb8220() {}
