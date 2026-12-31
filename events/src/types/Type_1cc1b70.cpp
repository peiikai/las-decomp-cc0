// 0x0e49aa0 _ZNK12Type_1cc1b706isTypeEPK8TypeInfo
// 0x0e49af0 _ZNK12Type_1cc1b708typeInfoEv
// 0x0e4ba60 _ZN12Type_1cc1b7014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b10 {
    Type_1cc1b10();
    TYPE_INFO_ROOT(Type_1cc1b10);
};

struct Type_1cc1b70 : Type_1cc1b10 {
    Type_1cc1b70();
    TYPE_INFO(Type_1cc1b70, Type_1cc1b10);
};

Type_1cc1b70::Type_1cc1b70() {}
