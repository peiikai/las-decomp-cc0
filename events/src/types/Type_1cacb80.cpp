// 0x10cf850 _ZNK12Type_1cacb806isTypeEPK8TypeInfo
// 0x10cf930 _ZNK12Type_1cacb808typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cacb80 : Type_1cab4d0 {
    Type_1cacb80();
    TYPE_INFO(Type_1cacb80, Type_1cab4d0);
};

Type_1cacb80::Type_1cacb80() {}
