// 0x082e810 _ZNK12Type_1cb27986isTypeEPK8TypeInfo
// 0x082e8f0 _ZNK12Type_1cb27988typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cb2798 : Type_1cab238 {
    Type_1cb2798();
    TYPE_INFO(Type_1cb2798, Type_1cab238);
};

Type_1cb2798::Type_1cb2798() {}
