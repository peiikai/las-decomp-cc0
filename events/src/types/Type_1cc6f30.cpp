// 0x0fdb840 _ZN12Type_1cc6f3014staticTypeInfoEv
// 0x100be20 _ZNK12Type_1cc6f306isTypeEPK8TypeInfo
// 0x100be70 _ZNK12Type_1cc6f308typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc6f30 : Type_1cc3150 {
    Type_1cc6f30();
    TYPE_INFO(Type_1cc6f30, Type_1cc3150);
};

Type_1cc6f30::Type_1cc6f30() {}
