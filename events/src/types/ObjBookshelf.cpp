// 0x0a9b9f0 _Z11createActorIL9ActorKind443E12ObjBookshelfENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a9bb30 _ZN12ActorFactory6createI12ObjBookshelfEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a9bf60 _ZNSt3__110shared_ptrI12ObjBookshelfED2Ev
// 0x0a9bfc0 _Z9makeActorI12ObjBookshelfENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a9c820 _ZNK12ObjBookshelf6isTypeEPK8TypeInfo
// 0x0a9c950 _ZNK12ObjBookshelf8typeInfoEv
// 0x0a9c970 _ZN12ObjBookshelf12registerSelfEv
// 0x0a9cda0 _Z6lockAsI12ObjBookshelf11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a9ced0 _ZN12ObjBookshelf14staticTypeInfoEv
// 0x0a9eae0 _ZNSt3__120__shared_ptr_emplaceI12ObjBookshelfNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a9eaf0 _ZNSt3__120__shared_ptr_emplaceI12ObjBookshelfNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0a9eb00 _Z11createActorIL9ActorKind444E12ObjBookshelfENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjBookshelf : Type_1cab3e8 {
    ObjBookshelf();
    explicit ObjBookshelf(const ActorInit& init);
    TYPE_INFO(ObjBookshelf, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjBookshelf() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBookshelfDoReaction, ObjBookshelf>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBookshelfDashReaction, ObjBookshelf>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBookshelf::ObjBookshelf() {}
DEFINE_REGISTER_SELF(ObjBookshelf)
