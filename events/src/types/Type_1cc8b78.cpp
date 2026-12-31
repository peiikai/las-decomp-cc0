// 0x0ff28c0 _ZNK12Type_1cc8b786isTypeEPK8TypeInfo
// 0x0ff29a0 _ZNK12Type_1cc8b788typeInfoEv
// 0x102a420 _ZNK15DerivedTypeInfoI12Type_1cc8b78E9isDerivedEPK8TypeInfo
#include "util/TypeInfo.h"

struct Type_1cc6ec0 {
    Type_1cc6ec0();
    TYPE_INFO_ROOT(Type_1cc6ec0);
};

struct Type_1cc8b78 : Type_1cc6ec0 {
    Type_1cc8b78();
    TYPE_INFO(Type_1cc8b78, Type_1cc6ec0);
};

Type_1cc8b78::Type_1cc8b78() {}
