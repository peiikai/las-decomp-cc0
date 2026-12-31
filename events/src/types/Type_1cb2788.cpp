// 0x082b950 _ZNK12Type_1cb27886isTypeEPK8TypeInfo
// 0x082b9e0 _ZNK12Type_1cb27888typeInfoEv
// 0x082c100 _ZN12Type_1cb278814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cb2788 : Type_1cab238 {
    Type_1cb2788();
    TYPE_INFO(Type_1cb2788, Type_1cab238);
};

Type_1cb2788::Type_1cb2788() {}
