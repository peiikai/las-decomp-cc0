// 0x100c640 _ZNK12Type_1cc8c986isTypeEPK8TypeInfo
// 0x100c690 _ZNK12Type_1cc8c988typeInfoEv
// 0x100c870 _ZN12Type_1cc8c9814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c98 : Type_1cc3150 {
    Type_1cc8c98();
    TYPE_INFO(Type_1cc8c98, Type_1cc3150);
};

Type_1cc8c98::Type_1cc8c98() {}
