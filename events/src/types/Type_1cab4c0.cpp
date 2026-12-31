// 0x10a7d40 _ZNK12Type_1cab4c06isTypeEPK8TypeInfo
// 0x10a7e20 _ZNK12Type_1cab4c08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cab4c0 : Type_1cab4d0 {
    Type_1cab4c0();
    TYPE_INFO(Type_1cab4c0, Type_1cab4d0);
};

Type_1cab4c0::Type_1cab4c0() {}
