// 0x1004aa0 _ZNK12Type_1cc8c486isTypeEPK8TypeInfo
// 0x1004af0 _ZNK12Type_1cc8c488typeInfoEv
// 0x1004cd0 _ZN12Type_1cc8c4814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c48 : Type_1cc3150 {
    Type_1cc8c48();
    TYPE_INFO(Type_1cc8c48, Type_1cc3150);
};

Type_1cc8c48::Type_1cc8c48() {}
