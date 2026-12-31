// 0x0867140 _ZNK12Type_1cb28386isTypeEPK8TypeInfo
// 0x0867220 _ZNK12Type_1cb28388typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cb2838 : Type_1cab238 {
    Type_1cb2838();
    TYPE_INFO(Type_1cb2838, Type_1cab238);
};

Type_1cb2838::Type_1cb2838() {}
