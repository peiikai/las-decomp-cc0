// 0x0e55af0 _ZNK12Type_1cc2b906isTypeEPK8TypeInfo
// 0x0e55b40 _ZNK12Type_1cc2b908typeInfoEv
// 0x0e55f60 _ZN12Type_1cc2b9014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b10 {
    Type_1cc1b10();
    TYPE_INFO_ROOT(Type_1cc1b10);
};

struct Type_1cc2b90 : Type_1cc1b10 {
    Type_1cc2b90();
    TYPE_INFO(Type_1cc2b90, Type_1cc1b10);
};

Type_1cc2b90::Type_1cc2b90() {}
