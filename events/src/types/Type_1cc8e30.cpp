// 0x103da40 _ZNK12Type_1cc8e306isTypeEPK8TypeInfo
// 0x103da90 _ZN12Type_1cc8e3014staticTypeInfoEv
// 0x103dae0 _ZNK12Type_1cc8e308typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6f10 {
    Type_1cc6f10();
    TYPE_INFO_ROOT(Type_1cc6f10);
};

struct Type_1cc8e30 : Type_1cc6f10 {
    Type_1cc8e30();
    TYPE_INFO(Type_1cc8e30, Type_1cc6f10);
};

Type_1cc8e30::Type_1cc8e30() {}
