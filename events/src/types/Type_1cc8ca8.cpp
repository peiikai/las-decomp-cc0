// 0x100ca40 _ZNK12Type_1cc8ca86isTypeEPK8TypeInfo
// 0x100ca90 _ZNK12Type_1cc8ca88typeInfoEv
// 0x100cc50 _ZN12Type_1cc8ca814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8ca8 : Type_1cc3150 {
    Type_1cc8ca8();
    TYPE_INFO(Type_1cc8ca8, Type_1cc3150);
};

Type_1cc8ca8::Type_1cc8ca8() {}
