// 0x00b3ca0 _ZNK15DerivedTypeInfoI12Type_1cac9e8E9isDerivedEPK8TypeInfo
// 0x00b3cf0 _ZN12Type_1cac9e814staticTypeInfoEv
// 0x10c2ff0 _ZNK12Type_1ccf6306isTypeEPK8TypeInfo
// 0x10c3040 _ZNK12Type_1ccf6308typeInfoEv
// 0x10c3070 _ZN12Type_1ccf63014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cac9e8 {
    Type_1cac9e8() {}
    TYPE_INFO_ROOT(Type_1cac9e8);
};

struct Type_1ccf630 : Type_1cac9e8 {
    Type_1ccf630();
    TYPE_INFO(Type_1ccf630, Type_1cac9e8);
};

Type_1ccf630::Type_1ccf630() {}
