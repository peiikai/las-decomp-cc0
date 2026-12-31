// 0x10052b0 _ZNK12Type_1cc8c686isTypeEPK8TypeInfo
// 0x1005300 _ZNK12Type_1cc8c688typeInfoEv
// 0x10054c0 _ZN12Type_1cc8c6814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c68 : Type_1cc3150 {
    Type_1cc8c68();
    TYPE_INFO(Type_1cc8c68, Type_1cc3150);
};

Type_1cc8c68::Type_1cc8c68() {}
