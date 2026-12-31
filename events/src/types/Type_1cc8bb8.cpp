// 0x0ffea50 _ZNK12Type_1cc8bb86isTypeEPK8TypeInfo
// 0x0ffeaa0 _ZNK12Type_1cc8bb88typeInfoEv
// 0x0ffec80 _ZN12Type_1cc8bb814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8bb8 : Type_1cc3150 {
    Type_1cc8bb8();
    TYPE_INFO(Type_1cc8bb8, Type_1cc3150);
};

Type_1cc8bb8::Type_1cc8bb8() {}
