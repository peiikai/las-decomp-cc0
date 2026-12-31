// 0x1005690 _ZNK12Type_1cc8c786isTypeEPK8TypeInfo
// 0x10056e0 _ZNK12Type_1cc8c788typeInfoEv
// 0x10058c0 _ZN12Type_1cc8c7814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c78 : Type_1cc3150 {
    Type_1cc8c78();
    TYPE_INFO(Type_1cc8c78, Type_1cc3150);
};

Type_1cc8c78::Type_1cc8c78() {}
