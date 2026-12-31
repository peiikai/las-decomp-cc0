// 0x0181bb0 _ZNK12Type_1cae0806isTypeEPK8TypeInfo
// 0x0181ca0 _ZNK12Type_1cae0808typeInfoEv
// 0x0181d00 _ZN12Type_1cae08012registerSelfEv
// 0x0182aa0 _Z6lockAsI12Type_1cae08011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0183070 _ZNK15DerivedTypeInfoI12Type_1cae090E9isDerivedEPK8TypeInfo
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

struct Type_1cae070 : Type_1cab400 {
    Type_1cae070();
    TYPE_INFO(Type_1cae070, Type_1cab400);
};

struct Type_1cae090 : Type_1cae070 {
    Type_1cae090() {}
    TYPE_INFO(Type_1cae090, Type_1cae070);
};

struct Type_1cae080 : Type_1cae090 {
    Type_1cae080();
    TYPE_INFO(Type_1cae080, Type_1cae090);
    REGISTER_SELF(Type_1cae080, NoList)
};

Type_1cae080::Type_1cae080() {}
