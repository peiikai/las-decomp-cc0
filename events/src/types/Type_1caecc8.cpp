// 0x02a7e50 _ZNSt3__110shared_ptrI12Type_1caecc8ED2Ev
// 0x02b3b00 _ZNK12Type_1caecc86isTypeEPK8TypeInfo
// 0x02b3b50 _ZNK12Type_1caecc88typeInfoEv
// 0x02b3b70 _ZN12Type_1caecc812registerSelfEv
// 0x02b40b0 _Z6lockAsI12Type_1caecc811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x02b41e0 _ZN12Type_1caecc814staticTypeInfoEv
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

struct Type_1caecc8 : Type_1cae060 {
    Type_1caecc8();
    TYPE_INFO(Type_1caecc8, Type_1cae060);
    REGISTER_SELF(Type_1caecc8, NoList)
};

Type_1caecc8::Type_1caecc8() {}
