// 0x0ffef50 _ZNK12Type_1cc8bd86isTypeEPK8TypeInfo
// 0x0ffefa0 _ZNK12Type_1cc8bd88typeInfoEv
// 0x0fff160 _ZN12Type_1cc8bd814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8bd8 : Type_1cc3150 {
    Type_1cc8bd8();
    TYPE_INFO(Type_1cc8bd8, Type_1cc3150);
};

Type_1cc8bd8::Type_1cc8bd8() {}
