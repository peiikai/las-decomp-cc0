// 0x1023f10 _ZN12Type_1cc8d0814staticTypeInfoEv
// 0x1026c00 _ZNK12Type_1cc8d086isTypeEPK8TypeInfo
// 0x1026c50 _ZNK12Type_1cc8d088typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc8d18 {
    Type_1cc8d18();
    TYPE_INFO_ROOT(Type_1cc8d18);
};

struct Type_1cc8d08 : Type_1cc8d18 {
    Type_1cc8d08();
    TYPE_INFO(Type_1cc8d08, Type_1cc8d18);
};

Type_1cc8d08::Type_1cc8d08() {}
