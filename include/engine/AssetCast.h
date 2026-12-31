#pragma once
// How a handle gives the file it stands for. Names are ours.
#include "engine/AssetBuffer.h"

namespace engine {
void waitFor(AssetPending* pending);        // 0x3dc20

// The kind of an asset, one object for each type.
template <class T> inline const AssetType& getAssetType() {
    static AssetType type;
    return type;
}
// The state of a file that is ready, a type of its own because its pointers have counts of their own (the owner is never the last one here).
struct ReadyState : AssetState {};
inline const std::shared_ptr<ReadyState>& getReady(const std::shared_ptr<AssetState>& file) { return reinterpret_cast<const std::shared_ptr<ReadyState>&>(file); }

// The file, if it is of the right kind.
template <class T> inline std::shared_ptr<T> castAsset(std::shared_ptr<ReadyState> file) {
    AssetState* state = file.get();
    const AssetType& type = getAssetType<T>();
    if (!state || !state->isKind(type)) return std::shared_ptr<T>();
    return std::shared_ptr<T>(file, reinterpret_cast<T*>(state));
}
template <class T> inline std::shared_ptr<T> getAsset(const AssetHandle& handle) {
    AssetPending* pending = handle.mPending.get();
    return pending ? (waitFor(pending), castAsset<T>(getReady(pending->mFile))) : castAsset<T>(getReady(handle.mFile));
}
}  // namespace engine
