// 0x017d360 _ZNK12Type_1cae0706isTypeEPK8TypeInfo
// 0x017d370 _ZNK12Type_1cae0708typeInfoEv
// 0x017d3d0 _ZN12Type_1cae07012registerSelfEv
// 0x017dd70 _Z6lockAsI12Type_1cae07011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x017ded0 _ZNSt3__110shared_ptrI12Type_1cae070ED2Ev
// 0x017df30 _ZN12Type_1cae0709checkTypeEPK8TypeInfo
// 0x0183100 _ZNK15DerivedTypeInfoI12Type_1cae070E9isDerivedEPK8TypeInfo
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
    REGISTER_SELF(Type_1cae070, NoList)
};

Type_1cae070::Type_1cae070() {}
