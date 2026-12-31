// nn::ui2d::RenderTargetTexture: the base of the textures that a layout draws itself.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
char* CopyString(const char* text);                                        // 0x1175010, a guess

// 0x11517a0 _ZN2nn4ui2d19RenderTargetTextureC2EPKc
RenderTargetTexture::RenderTargetTexture(const char* text) : target(nullptr), name(nullptr), order(0) {
    target = Layout::NewObj<RenderTarget>();
    target->owner = this;
    name = CopyString(text);
}

// 0x1151840 _ZN2nn4ui2d19RenderTargetTextureD2Ev
RenderTargetTexture::~RenderTargetTexture() { NN_SDK_ASSERT(target == nullptr); }

// 0x1151870 _ZN2nn4ui2d19RenderTargetTexture8FinalizeEPNS_3gfx6DeviceE
void RenderTargetTexture::Finalize(gfx::Device* device) {
    if (name) { Layout::FreeMemory(name); name = nullptr; }
    if (target) { target->Finalize(device); Layout::DeleteObj(target); target = nullptr; }
}

} }
