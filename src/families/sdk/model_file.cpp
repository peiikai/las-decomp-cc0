// build: lto ../../engine/ResDic.cpp
// flags: -g
// Looking up a member of a file of models by its name. The ones that archive_find.cpp uses are inlined there when linking.
#include "sdk/model_file.h"

namespace engine {
#define INLINE __attribute__((always_inline))
template <> INLINE const Model* ModelFile::find(const char* name) const { return mModels.find(name); }
template <> INLINE const Clip* ModelFile::find(const char* name) const { return mClips.find(name); }
template <> INLINE const MaterialClip* ModelFile::find(const char* name) const { return mMaterialClips.find(name); }
template <> INLINE const Texture* ModelFile::find(const char* name) const { return mTextures.find(name); }
// family 0x1046c00 _ZNK6engine9ModelFile4findINS_8BoneClipEEEPKT_PKc
template <> __attribute__((used, noinline)) const BoneClip* ModelFile::find(const char* name) const { return mBoneClips.find(name); }
// family 0x1047110 _ZNK6engine9ModelFile4findINS_9SceneClipEEEPKT_PKc
template <> __attribute__((used, noinline)) const SceneClip* ModelFile::find(const char* name) const { return mSceneClips.find(name); }
INLINE int CameraFile::find(const char* name) const { return mNames->find(name); }
}
