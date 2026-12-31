// 0x1052f60 _ZNK12Type_1cc8ee06isTypeEPK8TypeInfo
// 0x1052fb0 _ZN12Type_1cc8ee014staticTypeInfoEv
// 0x1053000 _ZNK12Type_1cc8ee08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6f10 {
    Type_1cc6f10();
    TYPE_INFO_ROOT(Type_1cc6f10);
};

struct Type_1cc8ee0 : Type_1cc6f10 {
    Type_1cc8ee0();
    TYPE_INFO(Type_1cc8ee0, Type_1cc6f10);
};

Type_1cc8ee0::Type_1cc8ee0() {}
