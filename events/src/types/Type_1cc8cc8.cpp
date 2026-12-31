// 0x1021f00 _ZNK12Type_1cc8cc86isTypeEPK8TypeInfo
// 0x1021f90 _ZNK12Type_1cc8cc88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc8cd8 {
    Type_1cc8cd8();
    TYPE_INFO_ROOT(Type_1cc8cd8);
};

struct Type_1cc8cc8 : Type_1cc8cd8 {
    Type_1cc8cc8();
    TYPE_INFO(Type_1cc8cc8, Type_1cc8cd8);
};

Type_1cc8cc8::Type_1cc8cc8() {}
