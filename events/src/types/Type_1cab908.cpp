// 0x0096ec0 _ZNK12Type_1cab9086isTypeEPK8TypeInfo
// 0x0096fa0 _ZNK12Type_1cab9088typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cab908 : Type_1cab4d0 {
    Type_1cab908();
    TYPE_INFO(Type_1cab908, Type_1cab4d0);
};

Type_1cab908::Type_1cab908() {}
