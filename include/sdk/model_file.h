#ifndef SDK_MODEL_FILE_H
#define SDK_MODEL_FILE_H
// A file of models as the engine sees it: tables with a dictionary of names each. Names are guesses.
#include "engine/ResDic.h"

namespace engine {
struct Clip { char _0[0x50]; };
struct BoneClip { char _0[0x50]; };
struct SceneClip { char _0[0x60]; };
struct MaterialClip { char _0[0x70]; };
struct Texture { char _0[0x10]; };
struct Model { char _0[0x78]; };
struct Camera;
template <class T> struct Table {
    T* mData;
    const nn::util::ResDic* mNames;
    T* find(const char* name) const {
        if (__builtin_expect(mNames != nullptr, 1)) {
            int index = mNames->find(name);
            if (index != -1) return &mData[index];
        }
        return nullptr;
    }
};
struct ModelFile {
    template <class T> const T* find(const char* name) const;
    char _0[0x28];
    Table<Model> mModels;                               // 0x28
    char _38[0x20];
    Table<Clip> mClips;                                 // 0x58
    Table<MaterialClip> mMaterialClips;                 // 0x68
    char _78[0x10];
    Table<BoneClip> mBoneClips;                         // 0x88
    Table<SceneClip> mSceneClips;                       // 0x98
    char _a8[0x10];
    Table<Texture> mTextures;                           // 0xb8
};
struct CameraFile {
    int find(const char* name) const;
    char _0[0x28];
    const Camera* const* mData;                         // 0x28
    char _30[8];
    const nn::util::ResDic* mNames;                     // 0x38 (always there)
};
}  // namespace engine
#endif
