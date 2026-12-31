// 0x0e52e60 _ZNK12Type_1cc2b706isTypeEPK8TypeInfo
// 0x0e52f00 _ZNK12Type_1cc2b708typeInfoEv
// 0x0e536d0 _ZN12Type_1cc2b7014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b30 {
    Type_1cc1b30() {}
    TYPE_INFO_ROOT(Type_1cc1b30);
};

struct Type_1cc1b20 : Type_1cc1b30 {
    Type_1cc1b20() {}
    TYPE_INFO(Type_1cc1b20, Type_1cc1b30);
};

struct Type_1cc2b70 : Type_1cc1b20 {
    Type_1cc2b70();
    TYPE_INFO(Type_1cc2b70, Type_1cc1b20);
};

Type_1cc2b70::Type_1cc2b70() {}
