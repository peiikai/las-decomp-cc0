// 0x0ffdaa0 _ZNK12Type_1cc8ba86isTypeEPK8TypeInfo
// 0x0ffdaf0 _ZNK12Type_1cc8ba88typeInfoEv
// 0x0ffdb40 _ZN12Type_1cc8ba814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8ba8 : Type_1cc3150 {
    Type_1cc8ba8();
    TYPE_INFO(Type_1cc8ba8, Type_1cc3150);
};

Type_1cc8ba8::Type_1cc8ba8() {}
