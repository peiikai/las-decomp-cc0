// 0x0ff1c00 _ZNK12Type_1cc8b686isTypeEPK8TypeInfo
// 0x0ff1c50 _ZNK12Type_1cc8b688typeInfoEv
// 0x0ff25d0 _ZN12Type_1cc8b6814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6f60 {
    Type_1cc6f60();
    TYPE_INFO_ROOT(Type_1cc6f60);
};

struct Type_1cc8b68 : Type_1cc6f60 {
    Type_1cc8b68();
    TYPE_INFO(Type_1cc8b68, Type_1cc6f60);
};

Type_1cc8b68::Type_1cc8b68() {}
