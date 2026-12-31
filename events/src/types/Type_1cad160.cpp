// 0x02ebcd0 _ZNK12Type_1cad1606isTypeEPK8TypeInfo
// 0x02ebd70 _ZNK12Type_1cad1608typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cac9e8 {
    Type_1cac9e8() {}
    TYPE_INFO_ROOT(Type_1cac9e8);
};

struct Type_1cac9d8 : Type_1cac9e8 {
    Type_1cac9d8() {}
    TYPE_INFO(Type_1cac9d8, Type_1cac9e8);
};

struct Type_1cad160 : Type_1cac9d8 {
    Type_1cad160();
    TYPE_INFO(Type_1cad160, Type_1cac9d8);
};

Type_1cad160::Type_1cad160() {}
