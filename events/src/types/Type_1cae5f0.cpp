// 0x01e1f80 _ZNK15DerivedTypeInfoI12Type_1cae5f0E9isDerivedEPK8TypeInfo
// 0x01e1fd0 _ZN12Type_1cae5f014staticTypeInfoEv
// 0x01f27c0 _ZNK12Type_1cae5f06isTypeEPK8TypeInfo
// 0x01f2940 _ZNK12Type_1cae5f08typeInfoEv
// 0x01f2960 _ZN12Type_1cae5f012registerSelfEv
// 0x01f2a10 _Z6lockAsI12Type_1cae5f011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01f2b40 _ZNSt3__110shared_ptrI12Type_1cae5f0ED2Ev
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

struct Type_1cae5f0 : Type_1cab400 {
    Type_1cae5f0();
    TYPE_INFO(Type_1cae5f0, Type_1cab400);
    REGISTER_SELF(Type_1cae5f0, NoList)
};

Type_1cae5f0::Type_1cae5f0() {}
