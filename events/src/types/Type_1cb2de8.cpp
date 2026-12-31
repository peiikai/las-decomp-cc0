// 0x0903720 _ZNK15DerivedTypeInfoI12Type_1cb2de8E9isDerivedEPK8TypeInfo
// 0x10aae60 _ZNK12Type_1cb2de86isTypeEPK8TypeInfo
// 0x10aaf40 _ZNK12Type_1cb2de88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cb2de8 : Type_1cab4d0 {
    Type_1cb2de8();
    TYPE_INFO(Type_1cb2de8, Type_1cab4d0);
};

Type_1cb2de8::Type_1cb2de8() {}
