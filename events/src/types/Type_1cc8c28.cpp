// 0x1000190 _ZNK12Type_1cc8c286isTypeEPK8TypeInfo
// 0x10001e0 _ZNK12Type_1cc8c288typeInfoEv
// 0x10003a0 _ZN12Type_1cc8c2814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c28 : Type_1cc3150 {
    Type_1cc8c28();
    TYPE_INFO(Type_1cc8c28, Type_1cc3150);
};

Type_1cc8c28::Type_1cc8c28() {}
