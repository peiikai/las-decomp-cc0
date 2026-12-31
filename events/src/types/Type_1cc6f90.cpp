// 0x0fe3ea0 _ZNK12Type_1cc6f906isTypeEPK8TypeInfo
// 0x0fe3fd0 _ZNK12Type_1cc6f908typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab218 {
    Type_1cab218();
    TYPE_INFO_ROOT(Type_1cab218);
};

struct Type_1cab208 : Type_1cab218 {
    Type_1cab208();
    TYPE_INFO(Type_1cab208, Type_1cab218);
};

struct Type_1cc6f90 : Type_1cab208 {
    Type_1cc6f90();
    TYPE_INFO(Type_1cc6f90, Type_1cab208);
};

Type_1cc6f90::Type_1cc6f90() {}
