// 0x0ffecd0 _ZNK12Type_1cc8bc86isTypeEPK8TypeInfo
// 0x0ffed20 _ZNK12Type_1cc8bc88typeInfoEv
// 0x0ffef00 _ZN12Type_1cc8bc814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8bc8 : Type_1cc3150 {
    Type_1cc8bc8();
    TYPE_INFO(Type_1cc8bc8, Type_1cc3150);
};

Type_1cc8bc8::Type_1cc8bc8() {}
