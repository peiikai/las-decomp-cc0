// 0x054f3c0 _ZNK12Type_1cb00706isTypeEPK8TypeInfo
// 0x054f3d0 _ZNK12Type_1cb00708typeInfoEv
// 0x054f430 _ZN12Type_1cb007012registerSelfEv
// 0x054fdd0 _Z6lockAsI12Type_1cb007011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x054ff30 _ZNSt3__110shared_ptrI12Type_1cb0070ED2Ev
// 0x054ff90 _ZN12Type_1cb00709checkTypeEPK8TypeInfo
// 0x0555390 _ZNK15DerivedTypeInfoI12Type_1cb0070E9isDerivedEPK8TypeInfo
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

struct Type_1cb0070 : Type_1cab400 {
    Type_1cb0070();
    TYPE_INFO(Type_1cb0070, Type_1cab400);
    REGISTER_SELF(Type_1cb0070, NoList)
};

Type_1cb0070::Type_1cb0070() {}
