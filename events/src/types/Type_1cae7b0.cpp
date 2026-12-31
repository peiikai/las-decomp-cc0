// 0x022c6f0 _ZNK15DerivedTypeInfoI12Type_1cae7b0E9isDerivedEPK8TypeInfo
// 0x022c740 _ZN12Type_1cae7b014staticTypeInfoEv
// 0x022fc30 _ZNK12Type_1cae7b06isTypeEPK8TypeInfo
// 0x022fdb0 _ZNK12Type_1cae7b08typeInfoEv
// 0x022fdd0 _ZN12Type_1cae7b012registerSelfEv
// 0x022fe80 _Z6lockAsI12Type_1cae7b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x022ffb0 _ZNSt3__110shared_ptrI12Type_1cae7b0ED2Ev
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

struct Type_1cae7b0 : Type_1cab400 {
    Type_1cae7b0();
    TYPE_INFO(Type_1cae7b0, Type_1cab400);
    REGISTER_SELF(Type_1cae7b0, NoList)
};

Type_1cae7b0::Type_1cae7b0() {}
