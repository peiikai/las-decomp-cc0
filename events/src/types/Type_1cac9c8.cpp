// 0x00e0ca0 _ZNK12Type_1cac9c86isTypeEPK8TypeInfo
// 0x00e0d40 _ZNK12Type_1cac9c88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cac9e8 {
    Type_1cac9e8() {}
    TYPE_INFO_ROOT(Type_1cac9e8);
};

struct Type_1cac9d8 : Type_1cac9e8 {
    Type_1cac9d8() {}
    TYPE_INFO(Type_1cac9d8, Type_1cac9e8);
};

struct Type_1cac9c8 : Type_1cac9d8 {
    Type_1cac9c8();
    TYPE_INFO(Type_1cac9c8, Type_1cac9d8);
};

Type_1cac9c8::Type_1cac9c8() {}
