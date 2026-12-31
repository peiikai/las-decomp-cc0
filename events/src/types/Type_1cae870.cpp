// 0x02507b0 _ZNK12Type_1cae8706isTypeEPK8TypeInfo
// 0x02508a0 _ZNK12Type_1cae8708typeInfoEv
// 0x0250900 _ZN12Type_1cae87012registerSelfEv
// 0x0250d50 _Z6lockAsI12Type_1cae87011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0251320 _ZNK15DerivedTypeInfoI12Type_1cae880E9isDerivedEPK8TypeInfo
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

struct Type_1cae860 : Type_1cab400 {
    Type_1cae860();
    TYPE_INFO(Type_1cae860, Type_1cab400);
};

struct Type_1cae880 : Type_1cae860 {
    Type_1cae880() {}
    TYPE_INFO(Type_1cae880, Type_1cae860);
};

struct Type_1cae870 : Type_1cae880 {
    Type_1cae870();
    TYPE_INFO(Type_1cae870, Type_1cae880);
    REGISTER_SELF(Type_1cae870, NoList)
};

Type_1cae870::Type_1cae870() {}
