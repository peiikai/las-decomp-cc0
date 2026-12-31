// 0x027a5c0 _ZNSt3__110shared_ptrI12Type_1caebf0ED2Ev
// 0x0292370 _ZNK12Type_1caebf06isTypeEPK8TypeInfo
// 0x02923c0 _ZNK12Type_1caebf08typeInfoEv
// 0x02923e0 _ZN12Type_1caebf012registerSelfEv
// 0x0292920 _Z6lockAsI12Type_1caebf011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0292a50 _ZN12Type_1caebf014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};

struct Type_1caccd8 : Type_1cab4a0 {
    Type_1caccd8();
    TYPE_INFO(Type_1caccd8, Type_1cab4a0);
};

struct Type_1cae060 : Type_1caccd8 {
    Type_1cae060();
    TYPE_INFO(Type_1cae060, Type_1caccd8);
};

struct Type_1caebf0 : Type_1cae060 {
    Type_1caebf0();
    TYPE_INFO(Type_1caebf0, Type_1cae060);
    REGISTER_SELF(Type_1caebf0, NoList)
};

Type_1caebf0::Type_1caebf0() {}
