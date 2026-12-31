// 0x0a35cd0 _ZNSt3__110shared_ptrI22ObjShellMansionPresentED2Ev
// 0x0a36490 _ZN22ObjShellMansionPresent14staticTypeInfoEv
// 0x0c55140 _Z11createActorIL9ActorKind462E22ObjShellMansionPresentENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c55280 _ZN12ActorFactory6createI22ObjShellMansionPresentEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c556b0 _Z9makeActorI22ObjShellMansionPresentENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c55750 _ZNSt3__110shared_ptrI22ObjShellMansionPresentE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0c55e20 _ZNK22ObjShellMansionPresent6isTypeEPK8TypeInfo
// 0x0c55f50 _ZNK22ObjShellMansionPresent8typeInfoEv
// 0x0c55f70 _ZN22ObjShellMansionPresent12registerSelfEv
// 0x0c563a0 _Z6lockAsI22ObjShellMansionPresent11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c582a0 _ZNSt3__120__shared_ptr_emplaceI22ObjShellMansionPresentNS_9allocatorIS1_EEED2Ev
// 0x0c582d0 _ZNSt3__120__shared_ptr_emplaceI22ObjShellMansionPresentNS_9allocatorIS1_EEED0Ev
// 0x0c58310 _ZNSt3__120__shared_ptr_emplaceI22ObjShellMansionPresentNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c58320 _ZNSt3__120__shared_ptr_emplaceI22ObjShellMansionPresentNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjShellMansionPresent : Type_1cab3e8 {
    ObjShellMansionPresent();
    explicit ObjShellMansionPresent(const ActorInit& init);  // 0x0c55880
    TYPE_INFO(ObjShellMansionPresent, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjShellMansionPresent() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjShellMansionPresent, ObjShellMansionPresent>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjShellMansionPresent::ObjShellMansionPresent() {}
DEFINE_REGISTER_SELF(ObjShellMansionPresent)
