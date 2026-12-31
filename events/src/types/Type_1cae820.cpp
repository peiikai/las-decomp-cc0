// 0x0243920 _ZNK12Type_1cae8206isTypeEPK8TypeInfo
// 0x0243a10 _ZNK12Type_1cae8208typeInfoEv
// 0x0243a70 _ZN12Type_1cae82012registerSelfEv
// 0x02444d0 _Z6lockAsI12Type_1cae82011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0244ac0 _ZNK15DerivedTypeInfoI12Type_1cae830E9isDerivedEPK8TypeInfo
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

struct Type_1cae810 : Type_1cab400 {
    Type_1cae810();
    TYPE_INFO(Type_1cae810, Type_1cab400);
};

struct Type_1cae830 : Type_1cae810 {
    Type_1cae830() {}
    TYPE_INFO(Type_1cae830, Type_1cae810);
};

struct Type_1cae820 : Type_1cae830 {
    Type_1cae820();
    TYPE_INFO(Type_1cae820, Type_1cae830);
    REGISTER_SELF(Type_1cae820, NoList)
};

Type_1cae820::Type_1cae820() {}
