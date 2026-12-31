// 0x00b3c00 _ZNK15DerivedTypeInfoI12Type_1cac9d8E9isDerivedEPK8TypeInfo
// 0x00b3c50 _ZN12Type_1cac9d814staticTypeInfoEv
// 0x00cea50 _ZNK12Type_1cac9b86isTypeEPK8TypeInfo
// 0x00ceaf0 _ZNK12Type_1cac9b88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cac9e8 {
    Type_1cac9e8() {}
    TYPE_INFO_ROOT(Type_1cac9e8);
};

struct Type_1cac9d8 : Type_1cac9e8 {
    Type_1cac9d8() {}
    TYPE_INFO(Type_1cac9d8, Type_1cac9e8);
};

struct Type_1cac9b8 : Type_1cac9d8 {
    Type_1cac9b8();
    TYPE_INFO(Type_1cac9b8, Type_1cac9d8);
};

Type_1cac9b8::Type_1cac9b8() {}
