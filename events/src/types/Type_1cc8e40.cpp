// 0x103e120 _ZNK12Type_1cc8e406isTypeEPK8TypeInfo
// 0x103e170 _ZN12Type_1cc8e4014staticTypeInfoEv
// 0x103e1c0 _ZNK12Type_1cc8e408typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6f10 {
    Type_1cc6f10();
    TYPE_INFO_ROOT(Type_1cc6f10);
};

struct Type_1cc8e40 : Type_1cc6f10 {
    Type_1cc8e40();
    TYPE_INFO(Type_1cc8e40, Type_1cc6f10);
};

Type_1cc8e40::Type_1cc8e40() {}
