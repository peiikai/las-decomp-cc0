// 0x0845830 _ZNK12Type_1cb27b86isTypeEPK8TypeInfo
// 0x0845910 _ZNK12Type_1cb27b88typeInfoEv
// 0x0851ef0 _ZN12Type_1cb27b814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cab2c0 : Type_1cab238 {
    Type_1cab2c0();
    TYPE_INFO(Type_1cab2c0, Type_1cab238);
};

struct Type_1cb27b8 : Type_1cab2c0 {
    Type_1cb27b8();
    TYPE_INFO(Type_1cb27b8, Type_1cab2c0);
};

Type_1cb27b8::Type_1cb27b8() {}
