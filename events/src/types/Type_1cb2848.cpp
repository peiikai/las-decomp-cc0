// 0x087db20 _ZNK12Type_1cb28486isTypeEPK8TypeInfo
// 0x087dc00 _ZNK12Type_1cb28488typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cb2848 : Type_1cab238 {
    Type_1cb2848();
    TYPE_INFO(Type_1cb2848, Type_1cab238);
};

Type_1cb2848::Type_1cb2848() {}
