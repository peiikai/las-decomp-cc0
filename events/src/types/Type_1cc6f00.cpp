// 0x0fd8e30 _ZNK12Type_1cc6f006isTypeEPK8TypeInfo
// 0x0fd8e80 _ZNK12Type_1cc6f008typeInfoEv
// 0x0fd94e0 _ZN12Type_1cc6f0014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6f10 {
    Type_1cc6f10();
    TYPE_INFO_ROOT(Type_1cc6f10);
};

struct Type_1cc6f00 : Type_1cc6f10 {
    Type_1cc6f00();
    TYPE_INFO(Type_1cc6f00, Type_1cc6f10);
};

Type_1cc6f00::Type_1cc6f00() {}
