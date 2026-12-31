// build: lto AssetRequests.cpp AssetUsers.cpp
// flags: -g
// level: O3
// The one who waits for a file that will not come any more is told so. In a file of its own: setFile (0xfbfd00) is not known here yet when the
// game's destructor is compiled. Names are ours.
#include "engine/AssetLoader.h"

namespace engine {

// 0x0fc5d80 _ZN6engine12AssetPendingD2Ev
AssetPending::~AssetPending() {
    if (!isDone()) setFile(nullptr);
}

}  // namespace engine
