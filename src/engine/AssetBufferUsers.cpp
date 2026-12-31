// build: lto AssetBuffers.cpp
// Only holds callers for AssetBuffers.cpp. Not code of the game.
#include "engine/AssetBuffer.h"

namespace engine {
__attribute__((used,minsize)) void use1(AssetBuffer* out, AssetManager& m, size_t size, void* small) { new (out) AssetBuffer(AssetBuffer::make(m, size, small)); new (out) AssetBuffer(AssetBuffer::make(m, size, small)); new (out) AssetBuffer(AssetBuffer::make(m, size, size)); new (out) AssetBuffer(AssetBuffer::make(m, size, size)); }
__attribute__((used,minsize)) void use2(AssetArchiveKey* out, AssetArchiveKey& k) { new (out) AssetArchiveKey(std::move(k)); new (out) AssetArchiveKey(std::move(k)); }
__attribute__((used,minsize)) void use3(AssetFilePointer* out, const AssetHandle& h) { new (out) AssetFilePointer(AssetFilePointer::make(h)); new (out) AssetFilePointer(AssetFilePointer::make(h)); }
}
