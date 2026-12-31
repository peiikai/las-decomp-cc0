// 0x103fa00 _ZNK12Type_1cc8e606isTypeEPK8TypeInfo
// 0x103fae0 _ZNK12Type_1cc8e608typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc8e70 {
    Type_1cc8e70() {}
    TYPE_INFO_ROOT(Type_1cc8e70);
};

struct Type_1cc8e60 : Type_1cc8e70 {
    Type_1cc8e60();
    TYPE_INFO(Type_1cc8e60, Type_1cc8e70);
};

Type_1cc8e60::Type_1cc8e60() {}
