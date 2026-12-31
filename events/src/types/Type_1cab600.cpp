// 0x1045760 _ZNK12Type_1cab6006isTypeEPK8TypeInfo
// 0x1045840 _ZNK12Type_1cab6008typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cab600 : Type_1cab4d0 {
    Type_1cab600();
    TYPE_INFO(Type_1cab600, Type_1cab4d0);
};

Type_1cab600::Type_1cab600() {}
