// 0x0c70340 _Z11createActorIL9ActorKind418E8ObjSlateENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c70480 _ZN12ActorFactory6createI8ObjSlateEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c708b0 _ZNSt3__110shared_ptrI8ObjSlateED2Ev
// 0x0c70910 _Z9makeActorI8ObjSlateENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c71000 _ZNK8ObjSlate6isTypeEPK8TypeInfo
// 0x0c71130 _ZNK8ObjSlate8typeInfoEv
// 0x0c71150 _ZN8ObjSlate12registerSelfEv
// 0x0c71660 _Z6lockAsI8ObjSlate11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c71790 _ZN8ObjSlate14staticTypeInfoEv
// 0x0c73160 _ZNSt3__120__shared_ptr_emplaceI8ObjSlateNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c73170 _ZNSt3__120__shared_ptr_emplaceI8ObjSlateNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjSlate : Type_1cab3e8 {
    ObjSlate();
    explicit ObjSlate(const ActorInit& init);
    TYPE_INFO(ObjSlate, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjSlate() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjSlate, ObjSlate>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjSlate::ObjSlate() {}
DEFINE_REGISTER_SELF(ObjSlate)
