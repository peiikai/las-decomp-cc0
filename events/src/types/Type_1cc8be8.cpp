// 0x0fff330 _ZNK12Type_1cc8be86isTypeEPK8TypeInfo
// 0x0fff380 _ZNK12Type_1cc8be88typeInfoEv
// 0x0fff560 _ZN12Type_1cc8be814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8be8 : Type_1cc3150 {
    Type_1cc8be8();
    TYPE_INFO(Type_1cc8be8, Type_1cc3150);
};

Type_1cc8be8::Type_1cc8be8() {}
