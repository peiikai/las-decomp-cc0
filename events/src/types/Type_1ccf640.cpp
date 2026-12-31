// 0x10c49d0 _ZNK12Type_1ccf6406isTypeEPK8TypeInfo
// 0x10c4a20 _ZNK12Type_1ccf6408typeInfoEv
// 0x10c4b60 _ZN12Type_1ccf64014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cac9e8 {
    Type_1cac9e8() {}
    TYPE_INFO_ROOT(Type_1cac9e8);
};

struct Type_1ccf640 : Type_1cac9e8 {
    Type_1ccf640();
    TYPE_INFO(Type_1ccf640, Type_1cac9e8);
};

Type_1ccf640::Type_1ccf640() {}
