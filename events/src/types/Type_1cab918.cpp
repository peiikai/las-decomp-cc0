// 0x00973f0 _ZNK12Type_1cab9186isTypeEPK8TypeInfo
// 0x00974d0 _ZNK12Type_1cab9188typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cab918 : Type_1cab4d0 {
    Type_1cab918();
    TYPE_INFO(Type_1cab918, Type_1cab4d0);
};

Type_1cab918::Type_1cab918() {}
