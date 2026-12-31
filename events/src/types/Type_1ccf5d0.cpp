// 0x10ab920 _ZNK12Type_1ccf5d06isTypeEPK8TypeInfo
// 0x10aba00 _ZNK12Type_1ccf5d08typeInfoEv
// 0x10abb70 _ZN12Type_1ccf5d014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cb2de8 : Type_1cab4d0 {
    Type_1cb2de8();
    TYPE_INFO(Type_1cb2de8, Type_1cab4d0);
};

struct Type_1ccf5d0 : Type_1cb2de8 {
    Type_1ccf5d0();
    TYPE_INFO(Type_1ccf5d0, Type_1cb2de8);
};

Type_1ccf5d0::Type_1ccf5d0() {}
