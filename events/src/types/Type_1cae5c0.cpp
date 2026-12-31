// 0x01e1e40 _ZNK15DerivedTypeInfoI12Type_1cae5c0E9isDerivedEPK8TypeInfo
// 0x01e1e90 _ZN12Type_1cae5c014staticTypeInfoEv
// 0x01e7610 _ZNK12Type_1cae5c06isTypeEPK8TypeInfo
// 0x01e7790 _ZNK12Type_1cae5c08typeInfoEv
// 0x01e77b0 _ZN12Type_1cae5c012registerSelfEv
// 0x01e7860 _Z6lockAsI12Type_1cae5c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01e7990 _ZNSt3__110shared_ptrI12Type_1cae5c0ED2Ev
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

struct Type_1cae5c0 : Type_1cab400 {
    Type_1cae5c0();
    TYPE_INFO(Type_1cae5c0, Type_1cab400);
    REGISTER_SELF(Type_1cae5c0, NoList)
};

Type_1cae5c0::Type_1cae5c0() {}
