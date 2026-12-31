// 0x0c86390 _ZNK12Type_1caf1486isTypeEPK8TypeInfo
// 0x0c86580 _ZNK12Type_1caf1488typeInfoEv
// 0x0c865e0 _ZN12Type_1caf14812registerSelfEv
// 0x0c86ee0 _Z6lockAsI12Type_1caf14811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1caf158 : Type_1cab3e8 {
    Type_1caf158();
    TYPE_INFO(Type_1caf158, Type_1cab3e8);
};

struct Type_1caf148 : Type_1caf158 {
    Type_1caf148();
    TYPE_INFO(Type_1caf148, Type_1caf158);
    REGISTER_SELF(Type_1caf148, NoList)
};

Type_1caf148::Type_1caf148() {}
