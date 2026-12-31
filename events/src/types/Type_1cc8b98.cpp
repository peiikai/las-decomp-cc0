// 0x0ff9170 _ZNK12Type_1cc8b986isTypeEPK8TypeInfo
// 0x0ff9310 _ZNK12Type_1cc8b988typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6ef0 {
    Type_1cc6ef0();
    TYPE_INFO_ROOT(Type_1cc6ef0);
};

struct Type_1cc6ee0 : Type_1cc6ef0 {
    Type_1cc6ee0();
    TYPE_INFO(Type_1cc6ee0, Type_1cc6ef0);
};

struct Type_1cc6ed0 : Type_1cc6ee0 {
    Type_1cc6ed0();
    TYPE_INFO(Type_1cc6ed0, Type_1cc6ee0);
};

struct Type_1cc8b98 : Type_1cc6ed0 {
    Type_1cc8b98();
    TYPE_INFO(Type_1cc8b98, Type_1cc6ed0);
};

Type_1cc8b98::Type_1cc8b98() {}
