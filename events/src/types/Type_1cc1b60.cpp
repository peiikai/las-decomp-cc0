// 0x0e459b0 _ZNK15DerivedTypeInfoI12Type_1cc1b30E9isDerivedEPK8TypeInfo
// 0x0e45a00 _ZN12Type_1cc1b3014staticTypeInfoEv
// 0x0e4b9d0 _ZNK15DerivedTypeInfoI12Type_1cc1b20E9isDerivedEPK8TypeInfo
// 0x0e51dc0 _ZNK12Type_1cc1b606isTypeEPK8TypeInfo
// 0x0e51eb0 _ZNK12Type_1cc1b608typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b30 {
    Type_1cc1b30() {}
    TYPE_INFO_ROOT(Type_1cc1b30);
};

struct Type_1cc1b20 : Type_1cc1b30 {
    Type_1cc1b20() {}
    TYPE_INFO(Type_1cc1b20, Type_1cc1b30);
};

struct Type_1cc1b60 : Type_1cc1b20 {
    Type_1cc1b60();
    TYPE_INFO(Type_1cc1b60, Type_1cc1b20);
};

Type_1cc1b60::Type_1cc1b60() {}
