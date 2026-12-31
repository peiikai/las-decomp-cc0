// 0x0fff730 _ZNK12Type_1cc8bf86isTypeEPK8TypeInfo
// 0x0fff780 _ZNK12Type_1cc8bf88typeInfoEv
// 0x0fff960 _ZN12Type_1cc8bf814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8bf8 : Type_1cc3150 {
    Type_1cc8bf8();
    TYPE_INFO(Type_1cc8bf8, Type_1cc3150);
};

Type_1cc8bf8::Type_1cc8bf8() {}
