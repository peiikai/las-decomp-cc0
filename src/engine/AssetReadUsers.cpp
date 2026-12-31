// build: lto AssetRead.cpp
// Only holds callers and placeholders for AssetRead.cpp. Not code of the game.
#include "engine/AssetBuffer.h"

namespace engine {
__attribute__((used,minsize)) void use1(AssetManager& m, const std::shared_ptr<AssetRequest>& r, const std::shared_ptr<AssetPending>& p, const std::shared_ptr<AssetReader>& e) { m.read(r, p, e); m.read(r, p, e); }
}
