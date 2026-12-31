// 0x0367fc0 _ZNK12Type_1caf1686isTypeEPK8TypeInfo
// 0x03680b0 _ZNK12Type_1caf1688typeInfoEv
// 0x0368110 _ZN12Type_1caf16812registerSelfEv
// 0x0368cb0 _Z6lockAsI12Type_1caf16811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0369550 _ZNK15DerivedTypeInfoI12Type_1caf178E9isDerivedEPK8TypeInfo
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

struct Type_1caf138 : Type_1cab400 {
    Type_1caf138();
    TYPE_INFO(Type_1caf138, Type_1cab400);
};

struct Type_1caf178 : Type_1caf138 {
    Type_1caf178() {}
    TYPE_INFO(Type_1caf178, Type_1caf138);
};

struct Type_1caf168 : Type_1caf178 {
    Type_1caf168();
    TYPE_INFO(Type_1caf168, Type_1caf178);
    REGISTER_SELF(Type_1caf168, NoList)
};

Type_1caf168::Type_1caf168() {}
