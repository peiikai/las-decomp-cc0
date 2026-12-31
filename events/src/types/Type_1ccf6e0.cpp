// 0x10ccb30 _ZNK12Type_1ccf6e06isTypeEPK8TypeInfo
// 0x10ccb80 _ZNK12Type_1ccf6e08typeInfoEv
// 0x10cce80 _ZN12Type_1ccf6e014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cac9e8 {
    Type_1cac9e8() {}
    TYPE_INFO_ROOT(Type_1cac9e8);
};

struct Type_1ccf6e0 : Type_1cac9e8 {
    Type_1ccf6e0();
    TYPE_INFO(Type_1ccf6e0, Type_1cac9e8);
};

Type_1ccf6e0::Type_1ccf6e0() {}
