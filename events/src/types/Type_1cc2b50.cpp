// 0x0e4eb70 _ZNK12Type_1cc2b506isTypeEPK8TypeInfo
// 0x0e4ebc0 _ZNK12Type_1cc2b508typeInfoEv
// 0x0e51d70 _ZN12Type_1cc2b5014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b10 {
    Type_1cc1b10();
    TYPE_INFO_ROOT(Type_1cc1b10);
};

struct Type_1cc2b50 : Type_1cc1b10 {
    Type_1cc2b50();
    TYPE_INFO(Type_1cc2b50, Type_1cc1b10);
};

Type_1cc2b50::Type_1cc2b50() {}
