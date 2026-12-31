// 0x0e468b0 _ZNK12Type_1cc1b506isTypeEPK8TypeInfo
// 0x0e46900 _ZNK12Type_1cc1b508typeInfoEv
// 0x0e49a50 _ZN12Type_1cc1b5014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b10 {
    Type_1cc1b10();
    TYPE_INFO_ROOT(Type_1cc1b10);
};

struct Type_1cc1b50 : Type_1cc1b10 {
    Type_1cc1b50();
    TYPE_INFO(Type_1cc1b50, Type_1cc1b10);
};

Type_1cc1b50::Type_1cc1b50() {}
