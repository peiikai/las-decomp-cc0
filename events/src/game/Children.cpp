// Looking through the children of an object: the versions for the classes that the game asks for. Names are guesses.
#include <functional>
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    TYPE_INFO(Type_1cab328, SceneObject);
};
struct Type_1cab348 : Type_1cab328 {
    TYPE_INFO(Type_1cab348, Type_1cab328);
};
struct Type_1cab2f8 : Type_1cab348 {
    TYPE_INFO(Type_1cab2f8, Type_1cab348);
};
struct Type_1cab3b8 : Type_1cab348 {
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};
struct Type_1cab3a8 : Type_1cab3b8 {
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
};
struct Type_1cab388 : Type_1cab3a8 {
    TYPE_INFO(Type_1cab388, Type_1cab3a8);
};
struct Type_1cab398 : Type_1cab3a8 {
    TYPE_INFO(Type_1cab398, Type_1cab3a8);
};
struct Type_1cab4a0 : Type_1cab3b8 {
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};
struct Type_1caccd8 : Type_1cab4a0 {
    TYPE_INFO(Type_1caccd8, Type_1cab4a0);
};
struct Type_1cab510 : Type_1cab328 {
    TYPE_INFO(Type_1cab510, Type_1cab328);
};
struct Type_1cab500 : Type_1cab510 {
    TYPE_INFO(Type_1cab500, Type_1cab510);
};
struct Type_1cab7f0 : Type_1cab328 {
    TYPE_INFO(Type_1cab7f0, Type_1cab328);
};
struct Type_1cacd18 : Type_1cab348 {
    TYPE_INFO(Type_1cacd18, Type_1cab348);
};
struct Type_1cacdb8 : Type_1cab328 {
    TYPE_INFO(Type_1cacdb8, Type_1cab328);
};

// 0x003a8b0 _Z9findChildI12Type_1cab4a0ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1cab4a0> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1cab4a0>&)>);
// 0x003efd0 _Z9findChildI12Type_1cab500ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1cab500> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1cab500>&)>);
// 0x008e900 _Z9findChildI12Type_1cab7f0ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1cab7f0> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1cab7f0>&)>);
// 0x00edf70 _Z9findChildI12Type_1caccd8ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1caccd8> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1caccd8>&)>);
// 0x00fa840 _Z9findChildI12Type_1cacd18ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1cacd18> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1cacd18>&)>);
// 0x00fd930 _Z9findChildI12Type_1cab2f8ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1cab2f8> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1cab2f8>&)>);
// 0x0163aa0 _Z9findChildI12Type_1cab510ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1cab510> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1cab510>&)>);
// 0x0d4f5a0 _Z9findChildI12Type_1cacdb8ENSt3__110shared_ptrIT_EEP5ActorNS1_8functionIFbRKS4_EEE
template std::shared_ptr<Type_1cacdb8> findChild(Actor*, std::function<bool(const std::shared_ptr<Type_1cacdb8>&)>);
// 0x001fa90 _Z13visitChildrenI12Type_1cab2f8EvP5ActorNSt3__18functionIFbRKNS3_10shared_ptrIT_EEEEE
template void visitChildren(Actor*, std::function<bool(const std::shared_ptr<Type_1cab2f8>&)>);
// 0x07c8d40 _Z13visitChildrenI12Type_1cab4a0EvP5ActorNSt3__18functionIFbRKNS3_10shared_ptrIT_EEEEE
template void visitChildren(Actor*, std::function<bool(const std::shared_ptr<Type_1cab4a0>&)>);
// 0x07ccdc0 _Z13visitChildrenI12Type_1cab388EvP5ActorNSt3__18functionIFbRKNS3_10shared_ptrIT_EEEEE
template void visitChildren(Actor*, std::function<bool(const std::shared_ptr<Type_1cab388>&)>);
// 0x07ccf60 _Z13visitChildrenI12Type_1cab398EvP5ActorNSt3__18functionIFbRKNS3_10shared_ptrIT_EEEEE
template void visitChildren(Actor*, std::function<bool(const std::shared_ptr<Type_1cab398>&)>);
