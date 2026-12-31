// 0x0837820 _ZNK12Type_1cab2286isTypeEPK8TypeInfo
// 0x0837900 _ZNK12Type_1cab2288typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cab228 : Type_1cab238 {
    Type_1cab228();
    TYPE_INFO(Type_1cab228, Type_1cab238);
};

Type_1cab228::Type_1cab228() {}
