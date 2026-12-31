// 0x0e40a50 _ZNK12Type_1cc1b406isTypeEPK8TypeInfo
// 0x0e40aa0 _ZNK12Type_1cc1b408typeInfoEv
// 0x0e46860 _ZN12Type_1cc1b4014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b10 {
    Type_1cc1b10();
    TYPE_INFO_ROOT(Type_1cc1b10);
};

struct Type_1cc1b40 : Type_1cc1b10 {
    Type_1cc1b40();
    TYPE_INFO(Type_1cc1b40, Type_1cc1b10);
};

Type_1cc1b40::Type_1cc1b40() {}
