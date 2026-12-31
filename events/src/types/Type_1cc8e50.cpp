// 0x103f400 _ZNK15DerivedTypeInfoI12Type_1cc8e70E9isDerivedEPK8TypeInfo
// 0x103f810 _ZNK12Type_1cc8e506isTypeEPK8TypeInfo
// 0x103f8f0 _ZNK12Type_1cc8e508typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc8e70 {
    Type_1cc8e70() {}
    TYPE_INFO_ROOT(Type_1cc8e70);
};

struct Type_1cc8e50 : Type_1cc8e70 {
    Type_1cc8e50();
    TYPE_INFO(Type_1cc8e50, Type_1cc8e70);
};

Type_1cc8e50::Type_1cc8e50() {}
