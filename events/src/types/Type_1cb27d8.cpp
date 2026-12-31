// 0x1048490 _ZNK12Type_1cb27d86isTypeEPK8TypeInfo
// 0x1048570 _ZNK12Type_1cb27d88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cb27d8 : Type_1cab4d0 {
    Type_1cb27d8();
    TYPE_INFO(Type_1cb27d8, Type_1cab4d0);
};

Type_1cb27d8::Type_1cb27d8() {}
