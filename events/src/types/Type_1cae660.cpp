// 0x01f5370 _ZNK12Type_1cae6606isTypeEPK8TypeInfo
// 0x01f54f0 _ZNK12Type_1cae6608typeInfoEv
// 0x01f5510 _ZN12Type_1cae66012registerSelfEv
// 0x01f5eb0 _Z6lockAsI12Type_1cae66011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01f5fe0 _ZNSt3__110shared_ptrI12Type_1cae660ED2Ev
// 0x01f6040 _ZN12Type_1cae66014staticTypeInfoEv
// 0x01fcce0 _ZNK15DerivedTypeInfoI12Type_1cae660E9isDerivedEPK8TypeInfo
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

struct Type_1cae660 : Type_1cab400 {
    Type_1cae660();
    TYPE_INFO(Type_1cae660, Type_1cab400);
    REGISTER_SELF(Type_1cae660, NoList)
};

Type_1cae660::Type_1cae660() {}
