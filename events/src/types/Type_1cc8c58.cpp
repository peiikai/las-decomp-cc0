// 0x1004ea0 _ZNK12Type_1cc8c586isTypeEPK8TypeInfo
// 0x1004ef0 _ZNK12Type_1cc8c588typeInfoEv
// 0x10050d0 _ZN12Type_1cc8c5814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c58 : Type_1cc3150 {
    Type_1cc8c58();
    TYPE_INFO(Type_1cc8c58, Type_1cc3150);
};

Type_1cc8c58::Type_1cc8c58() {}
