// 0x0fff9b0 _ZNK12Type_1cc8c086isTypeEPK8TypeInfo
// 0x0fffa00 _ZNK12Type_1cc8c088typeInfoEv
// 0x0fffbe0 _ZN12Type_1cc8c0814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c08 : Type_1cc3150 {
    Type_1cc8c08();
    TYPE_INFO(Type_1cc8c08, Type_1cc3150);
};

Type_1cc8c08::Type_1cc8c08() {}
