// build: lto AssetBuffers.cpp AssetBufferUsers.cpp AssetManager.cpp
// flags: -g
// level: O3
// A file of its own: the callers in AssetBuffers.cpp do not know yet that this one only reads its argument (their last call is no jump). Names are ours.
#include "engine/AssetBuffer.h"

namespace engine {

// 0x0fc48e0 _ZN6engine16AssetFilePointer4makeENSt3__110shared_ptrINS_10AssetStateEEE
AssetFilePointer AssetFilePointer::make(std::shared_ptr<AssetState> file) {
    AssetState* state = file.get();
    const AssetType& type = getFileType();
    if (!state || !state->isKind(type)) {
        return AssetFilePointer();
    }
    return AssetFilePointer(file, reinterpret_cast<AssetFile*>(state));
}

}  // namespace engine
