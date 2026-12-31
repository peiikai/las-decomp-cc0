// 0x1086230 _ZNK12Type_1ccefc06isTypeEPK8TypeInfo
// 0x1086280 _ZNK12Type_1ccefc08typeInfoEv
// 0x1086e10 _ZN12Type_1ccefc014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1ccefc0 : Type_1cc3150 {
    Type_1ccefc0();
    TYPE_INFO(Type_1ccefc0, Type_1cc3150);
};

Type_1ccefc0::Type_1ccefc0() {}
