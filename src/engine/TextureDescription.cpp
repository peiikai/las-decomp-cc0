// build: lto
// The two ways to describe a texture that is to be made. The addresses are in GpuTexture.cpp, which is linked with this file.
#include "engine/GraphicsResources.h"
#include "engine/RenderTargets.h"

namespace engine {

inline void* device() { return Graphics::instance().mResources->mDevice; }

void GfxTextureDescription::setDefault() { mInfo.setDefault(); }
void GfxTextureDescription::setWidth(int width) { mInfo.mWidth = width; }
void GfxTextureDescription::setHeight(int height) { mInfo.mHeight = height; }
void GfxTextureDescription::setFormat(int format) { mInfo.mFormat = format; }
void GfxTextureDescription::setUsage(int usage) { mInfo.mUsage = usage; }
int GfxTextureDescription::getArrayLength() const { return mInfo.mArrayLength; }
int GfxTextureDescription::getWidth() const { return mInfo.mWidth; }
int GfxTextureDescription::getHeight() const { return mInfo.mHeight; }
int GfxTextureDescription::getFormat() const { return mInfo.mFormat; }
size_t GfxTextureDescription::calculateSize() const { return nn::gfx::calculateTextureSize(device(), mInfo); }
size_t GfxTextureDescription::calculateAlignment() const { return nn::gfx::calculateTextureAlignment(device(), mInfo); }

void NvnTextureDescription::setDefault() { mBuilder.setDefaults(); }
void NvnTextureDescription::setWidth(int width) { mBuilder.setWidth(width); }
void NvnTextureDescription::setHeight(int height) { mBuilder.setHeight(height); }
void NvnTextureDescription::setFormat(int format) {
    mBuilder.setFormat(format);
    mFormat = format;
}
void NvnTextureDescription::setUsage(int usage) { mBuilder.setUsage(usage); }
int NvnTextureDescription::getArrayLength() const { return mBuilder.mArrayLength; }
int NvnTextureDescription::getWidth() const { return mBuilder.mWidth; }
int NvnTextureDescription::getHeight() const { return mBuilder.mHeight; }
int NvnTextureDescription::getFormat() const { return mFormat; }
size_t NvnTextureDescription::calculateSize() const { return calculateTextureSize(device(), mBuilder); }
size_t NvnTextureDescription::calculateAlignment() const { return calculateTextureAlignment(device(), mBuilder); }

}  // namespace engine
