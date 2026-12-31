// 0x10aab30 _ZNK12Type_1cb2dd86isTypeEPK8TypeInfo
// 0x10aac70 _ZNK12Type_1cb2dd88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cb2de8 : Type_1cab4d0 {
    Type_1cb2de8();
    TYPE_INFO(Type_1cb2de8, Type_1cab4d0);
};

struct Type_1cb2dd8 : Type_1cb2de8 {
    Type_1cb2dd8();
    TYPE_INFO(Type_1cb2dd8, Type_1cb2de8);
};

Type_1cb2dd8::Type_1cb2dd8() {}
