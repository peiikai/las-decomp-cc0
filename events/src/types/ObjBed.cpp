// 0x0a43fa0 _ZN6ObjBed14staticTypeInfoEv
// 0x0a7f6b0 _Z11createActorIL9ActorKind303E6ObjBedENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a7f7e0 _ZN12ActorFactory6createI6ObjBedEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a7fca0 _Z9makeActorI6ObjBedENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a805e0 _ZNK6ObjBed6isTypeEPK8TypeInfo
// 0x0a80710 _ZNK6ObjBed8typeInfoEv
// 0x0a80730 _ZN6ObjBed12registerSelfEv
// 0x0a80ba0 _Z6lockAsI6ObjBed11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a82630 _ZNSt3__120__shared_ptr_emplaceI6ObjBedNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a82640 _ZNSt3__120__shared_ptr_emplaceI6ObjBedNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0a82650 _Z11createActorIL9ActorKind547E6ObjBedENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjBed : Type_1cab3e8 {
    ObjBed();
    explicit ObjBed(const ActorInit& init);
    TYPE_INFO(ObjBed, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjBed() override;
    char _b0[0x220];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBed, ObjBed>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBed2, ObjBed>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBed::ObjBed() {}
DEFINE_REGISTER_SELF(ObjBed)
