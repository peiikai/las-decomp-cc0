// build: lto model_file.cpp ../../engine/ResDic.cpp
// flags: -g
// Looking up a member of a loaded file of models: what was found keeps the file. Names are guesses.
#include <memory>
#include "sdk/model_file.h"

namespace engine {
struct Archive : std::enable_shared_from_this<Archive> {
    virtual ~Archive();
    char _18[0x68];
    const ModelFile* mFile;                             // 0x80
};
template <class T> struct Found {                       // what was found, and the file that has to stay
    Found(std::shared_ptr<const Archive> archive, const T* data) : mArchive(archive), mData(data) {}
    std::shared_ptr<const Archive> mArchive;
    const T* mData;
};
template <class T> __attribute__((noinline)) Found<T> findIn(const Archive* archive, const char* name) {
    const T* data = archive->mFile->find<T>(name);
    return Found<T>(archive->shared_from_this(), data);
}
template <class T> __attribute__((used)) void useFindIn(Found<T>* out, const Archive* archive, const char* name) { out[0] = findIn<T>(archive, name); out[1] = findIn<T>(archive, name); }
// family 0x1046260 _ZN6engine6findInINS_5ModelEEENS_5FoundIT_EEPKNS_7ArchiveEPKc
template void useFindIn<Model>(Found<Model>*, const Archive*, const char*);
// family 0x1046550 _ZN6engine6findInINS_4ClipEEENS_5FoundIT_EEPKNS_7ArchiveEPKc
template void useFindIn<Clip>(Found<Clip>*, const Archive*, const char*);
// family 0x1046840 _ZN6engine6findInINS_12MaterialClipEEENS_5FoundIT_EEPKNS_7ArchiveEPKc
template void useFindIn<MaterialClip>(Found<MaterialClip>*, const Archive*, const char*);
// family 0x1046e30 _ZN6engine6findInINS_7TextureEEENS_5FoundIT_EEPKNS_7ArchiveEPKc
template void useFindIn<Texture>(Found<Texture>*, const Archive*, const char*);

struct CameraArchive : std::enable_shared_from_this<CameraArchive> {
    virtual ~CameraArchive();
    char _18[0x68];
    const CameraFile* mFile;                            // 0x80
};
struct FoundCamera {
    FoundCamera() : mData(nullptr) {}
    FoundCamera(std::shared_ptr<const CameraArchive> archive, const Camera* data) : mArchive(archive), mData(data) {}
    std::shared_ptr<const CameraArchive> mArchive;
    const Camera* mData;
};
// family 0x1048940 _ZN6engine10findCameraEPKNS_13CameraArchiveEPKc
__attribute__((noinline)) FoundCamera findCamera(const CameraArchive* archive, const char* name) {
    const CameraFile* file = archive->mFile;
    int index = file->find(name);
    if (index != -1) {
        const Camera* data = file->mData[index];
        return FoundCamera(archive->shared_from_this(), data);
    }
    return FoundCamera();
}
__attribute__((used)) void useFindCamera(FoundCamera* out, const CameraArchive* archive, const char* name) { out[0] = findCamera(archive, name); out[1] = findCamera(archive, name); }
}
