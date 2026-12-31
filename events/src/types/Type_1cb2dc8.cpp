// 0x0902e80 _ZN12Type_1cb2dc814staticTypeInfoEv
// 0x10ad130 _ZNK12Type_1cb2dc86isTypeEPK8TypeInfo
// 0x10ad1c0 _ZNK12Type_1cb2dc88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cb2dc8 : Type_1cab4d0 {
    Type_1cb2dc8();
    TYPE_INFO(Type_1cb2dc8, Type_1cab4d0);
};

Type_1cb2dc8::Type_1cb2dc8() {}
