// build: lto
// Textures of the size of the screen: how they are destroyed and shared.
#include <memory>
#include "engine/Heap.h"
#include "engine/Texture.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

#define SCREEN_TEXTURE(Class) \
    class Class { \
    public: \
        virtual bool isKindOf(const void* type) const; \
        virtual const void* getType() const; \
        virtual ~Class(); \
    };
SCREEN_TEXTURE(ScreenColor)     // vtable 0x1c46e50, size 0x268
SCREEN_TEXTURE(ScreenTarget)    // vtable 0x1c46e80, size 0x268
SCREEN_TEXTURE(ShadowTarget)    // made by 0x1023070
SCREEN_TEXTURE(CaptureBuffer)
SCREEN_TEXTURE(UnknownTexture)  // used by 0x9139f0

template <class T> void destroyTexture(T* texture) {
    Graphics::instance();
    texture->~T();
    deallocate(texture);
}
template <class T> struct TextureDelete {
    void operator()(T* texture) const { destroyTexture(texture); }
};
template <class T> void share(std::shared_ptr<T>* out, T* texture) {
    new (out) std::shared_ptr<T>(texture, TextureDelete<T>());
}

// 0x107c280 _ZN6engine14destroyTextureINS_13CaptureBufferEEEvPT_
template USED void destroyTexture(CaptureBuffer* texture);
// 0x107c350 _ZN6engine14destroyTextureINS_11ScreenColorEEEvPT_
template USED void destroyTexture(ScreenColor* texture);
// 0x107c420 _ZN6engine14destroyTextureINS_12ScreenTargetEEEvPT_
template USED void destroyTexture(ScreenTarget* texture);
// 0x107c4f0 _ZN6engine14destroyTextureINS_14UnknownTextureEEEvPT_
template USED void destroyTexture(UnknownTexture* texture);

// 0x100ae90 _ZN6engine5shareINS_12ShadowTargetEEEvPNSt3__110shared_ptrIT_EEPS4_
template USED void share(std::shared_ptr<ShadowTarget>* out, ShadowTarget* texture);
// 0x100afd0 _ZNSt3__120__shared_ptr_pointerIPN6engine12ShadowTargetENS1_13TextureDeleteIS2_EENS_9allocatorIS2_EEE16__on_zero_sharedEv
// 0x1080630 _ZN6engine5shareINS_11ScreenColorEEEvPNSt3__110shared_ptrIT_EEPS4_
template USED void share(std::shared_ptr<ScreenColor>* out, ScreenColor* texture);
// 0x1080f30 _ZNSt3__120__shared_ptr_pointerIPN6engine11ScreenColorENS1_13TextureDeleteIS2_EENS_9allocatorIS2_EEE16__on_zero_sharedEv
// 0x10807f0 _ZN6engine5shareINS_12ScreenTargetEEEvPNSt3__110shared_ptrIT_EEPS4_
template USED void share(std::shared_ptr<ScreenTarget>* out, ScreenTarget* texture);
// 0x1080c00 _ZNSt3__120__shared_ptr_pointerIPN6engine12ScreenTargetENS1_13TextureDeleteIS2_EENS_9allocatorIS2_EEE16__on_zero_sharedEv

}  // namespace engine
