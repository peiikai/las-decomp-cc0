// 0x1023f60 _ZN12Type_1cc8ce814staticTypeInfoEv
// 0x1027030 _ZNK12Type_1cc8ce86isTypeEPK8TypeInfo
// 0x1027080 _ZNK12Type_1cc8ce88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc8cf8 {
    Type_1cc8cf8();
    TYPE_INFO_ROOT(Type_1cc8cf8);
};

struct Type_1cc8ce8 : Type_1cc8cf8 {
    Type_1cc8ce8();
    TYPE_INFO(Type_1cc8ce8, Type_1cc8cf8);
};

Type_1cc8ce8::Type_1cc8ce8() {}
