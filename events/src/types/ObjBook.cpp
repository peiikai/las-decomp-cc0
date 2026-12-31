// 0x0a93d20 _Z11createActorIL9ActorKind193E7ObjBookENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a93e60 _ZN12ActorFactory6createI7ObjBookEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a94290 _ZNSt3__110shared_ptrI7ObjBookED2Ev
// 0x0a942f0 _Z9makeActorI7ObjBookENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a949e0 _ZNK7ObjBook6isTypeEPK8TypeInfo
// 0x0a94b10 _ZNK7ObjBook8typeInfoEv
// 0x0a94b30 _ZN7ObjBook12registerSelfEv
// 0x0a95040 _Z6lockAsI7ObjBook11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a95170 _ZN7ObjBook14staticTypeInfoEv
// 0x0a97990 _ZNSt3__120__shared_ptr_emplaceI7ObjBookNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a979a0 _ZNSt3__120__shared_ptr_emplaceI7ObjBookNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjBook : Type_1cab3e8 {
    ObjBook();
    explicit ObjBook(const ActorInit& init);
    TYPE_INFO(ObjBook, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjBook() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBook, ObjBook>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBook::ObjBook() {}
DEFINE_REGISTER_SELF(ObjBook)
