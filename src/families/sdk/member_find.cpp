// build: lto model_obj.cpp ../../engine/ResDic.cpp
// flags: -g
// Finding something by its name and using the number right away. Names are guesses.
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include "engine/ResDic.h"
#include "engine/FixedString.h"
#include "sdk/model_obj.h"

namespace engine {
using nn::util::ResDic;
inline int findMember(const ResDic* names, const char* name) {
    if (__builtin_expect(names != nullptr, 1)) return names->find(name);
    return -1;
}

struct Span { const void* data; long size; };
struct AnimationFile {
    struct Entry { char _0[0x88]; Span data; };         // 0x88
    char _0[0x28];
    const Entry* const* mEntries;                       // 0x28
    char _30[8];
    const ResDic* mNames;                               // 0x38 (always there)
};
// family 0x1043180 _ZN6engine8findDataEPKcPKNS_13AnimationFileE
__attribute__((used, noinline)) Span findData(const char* name, const AnimationFile* file) {
    int index = file->mNames->find(name);
    if (index == -1) return Span{ nullptr, -1 };
    return file->mEntries[index]->data;
}

struct ShaderArchive {
    struct Model { char _0[0x100]; };
    char _0[0x10];
    const Model* mModels;                               // 0x10
    const ResDic* mNames;                               // 0x18
    const Model* find(const char* name) const {
        int index = findMember(mNames, name);
        if (index != -1) return &mModels[index];
        return nullptr;
    }
};
struct ShaderHolder { char _0[0x30]; const ShaderArchive* mArchive; };              // 0x30
struct ShaderStore {
    const ShaderHolder* getHolder(const char* name, size_t length) const;           // 0x1029020
    const ShaderArchive::Model* findModel(const char* archive, const char* name) const;
};
// family 0x1028dc0 _ZNK6engine11ShaderStore9findModelEPKcS2_
__attribute__((used, noinline)) const ShaderArchive::Model* ShaderStore::findModel(const char* archive, const char* name) const {
    const ShaderHolder* holder = getHolder(archive, archive ? std::strlen(archive) : 0);
    if (!holder) return nullptr;
    if (!holder->mArchive) return nullptr;
    return holder->mArchive->find(name);
}

struct BoneHook { char _0[0x10]; struct Target { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual int run(int value); }* mTarget; };
struct ModelUser {
    using Function = std::function<void(int, void*)>;
    int setHook(int bone, Function hook);               // 0x103c270
    int setHook(const char* name, const Function& hook);
    int runHook(const char* name, int value);
    char _0[0x60];
    const ModelObj* mModel;                             // 0x60
    char _68[0x290 - 0x68];
    struct Signal { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int connect(const std::function<void(const bool&)>& function); }* mUpdated;        // 0x290
    char _298[0x2d8 - 0x298];
    std::map<int, BoneHook*> mHooks;                    // 0x2d8, the root at 0x2e0
};
// family 0x103bf70 _ZN6engine9ModelUser7setHookEPKcRKNSt3__18functionIFviPvEEE
__attribute__((used, noinline)) int ModelUser::setHook(const char* name, const Function& hook) { return setHook(mModel->findBone(name), hook); }
// family 0x103d2b0 _ZN6engine9ModelUser7runHookEPKci
__attribute__((used, noinline)) int ModelUser::runHook(const char* name, int value) {
    int bone = mModel->findBone(name);
    auto it = mHooks.lower_bound(bone);
    if (it == mHooks.end() || it->first > bone) return 0;
    return it->second->mTarget->run(value);
}

struct Owner { char _0[0x148]; ModelUser* mModel; };    // 0x148
struct Part {
    int findBone(const char* name, size_t length) const;
    char _0[0x70];
    const Owner* mOwner;                                // 0x70
};
// OPEN 0xcc940 _ZNK6engine4Part8findBoneEPKcm: the blocks at the end stand in another order
__attribute__((used, noinline)) int Part::findBone(const char* name, size_t length) const {
    if (length == 0) return -1;
    FixedString<64> text(TextPart(name, length));
    return mOwner->mModel->mModel->findBone(text.mText);
}

struct Name : FixedString<32> {                         // setting it cannot fail for the caller
    void set(const char* text) noexcept { assign(text); }
};
struct Follower {                                       // stays at a bone of a model
    void follow(const std::shared_ptr<Owner>& owner, const char* bone);
    virtual ~Follower();
    std::shared_ptr<Owner> mOwner;                      // 0x8
    char _18[0x58];
    int mConnection;                                    // 0x70
    Name mName;                              // 0x78
    int mBone;                                          // 0xa0
};
}
namespace per { struct FollowerUpdate { engine::Follower* self; void operator()(const bool& enabled) const; }; }
namespace engine {
// family 0xfd4580 _ZN6engine8Follower6followERKNSt3__110shared_ptrINS_5OwnerEEEPKc
__attribute__((used, noinline)) void Follower::follow(const std::shared_ptr<Owner>& owner, const char* bone) {
    mOwner = owner;
    mName.set(bone);
    mBone = mOwner->mModel->mModel->findBone(mName.mText);
    if (mBone != -1) {
        std::function<void(const bool&)> update = per::FollowerUpdate{ this };
        mConnection = mOwner->mModel->mUpdated->connect(update);
    }
}
}
