// 0x0c6b580 _Z11createActorIL9ActorKind404E15ObjSinkingSwordENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c6b6c0 _ZN12ActorFactory6createI15ObjSinkingSwordEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c6baf0 _ZNSt3__110shared_ptrI15ObjSinkingSwordED2Ev
// 0x0c6bb50 _Z9makeActorI15ObjSinkingSwordENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c6bdb0 _ZNK15ObjSinkingSword6isTypeEPK8TypeInfo
// 0x0c6bf30 _ZNK15ObjSinkingSword8typeInfoEv
// 0x0c6bf50 _ZN15ObjSinkingSword12registerSelfEv
// 0x0c6c020 _Z6lockAsI15ObjSinkingSword11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c6c150 _ZN15ObjSinkingSword14staticTypeInfoEv
// 0x0c6c350 _ZNSt3__120__shared_ptr_emplaceI15ObjSinkingSwordNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c6c360 _ZNSt3__120__shared_ptr_emplaceI15ObjSinkingSwordNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cadf10 : Type_1cab3e8 {
    Type_1cadf10();
    TYPE_INFO(Type_1cadf10, Type_1cab3e8);
};

struct ObjSinkingSword : Type_1cadf10 {
    ObjSinkingSword();
    explicit ObjSinkingSword(const ActorInit& init);
    TYPE_INFO(ObjSinkingSword, Type_1cadf10);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjSinkingSword() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjSinkingSword, ObjSinkingSword>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjSinkingSword::ObjSinkingSword() {}
DEFINE_REGISTER_SELF(ObjSinkingSword)
