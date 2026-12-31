// 0x1003ac0 _ZNK12Type_1cc8c386isTypeEPK8TypeInfo
// 0x1003b10 _ZNK12Type_1cc8c388typeInfoEv
// 0x10040f0 _ZN12Type_1cc8c3814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c38 : Type_1cc3150 {
    Type_1cc8c38();
    TYPE_INFO(Type_1cc8c38, Type_1cc3150);
};

Type_1cc8c38::Type_1cc8c38() {}
