// 0x0e3ff10 _ZNK12Type_1cc1b006isTypeEPK8TypeInfo
// 0x0e3ff60 _ZNK12Type_1cc1b008typeInfoEv
// 0x0e40960 _ZN12Type_1cc1b0014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b10 {
    Type_1cc1b10();
    TYPE_INFO_ROOT(Type_1cc1b10);
};

struct Type_1cc1b00 : Type_1cc1b10 {
    Type_1cc1b00();
    TYPE_INFO(Type_1cc1b00, Type_1cc1b10);
};

Type_1cc1b00::Type_1cc1b00() {}
