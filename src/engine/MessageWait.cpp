// build: lto
// Loads all .msbt files of a message project.
#include "engine/AssetWait.h"
#include "engine/MessageFile.h"
#include <functional>

#define USED __attribute__((used))

namespace engine {
class WaitedFile;                       // an AssetPending, with counts of its own
using MessageGetter = std::function<std::shared_ptr<WaitedFile>(const int&)>;
void addWait(AssetWait* wait, const std::shared_ptr<AssetWaitBase>& self, const std::shared_ptr<WaitedFile>& file);      // 0xdced0

// 0x10ade90 _ZN6engine10waitForAllEiRKNSt3__18functionIFNS0_10shared_ptrINS_10WaitedFileEEERKiEEE
__attribute__((noinline)) std::shared_ptr<AssetWaitBase> waitForAll(int count, const MessageGetter& get) {
    std::shared_ptr<AssetWait> wait = makeWait();
    ++wait->mCount;                     // nothing is over before all are in
    for (int i = 0; i != count; ++i) addWait(wait.get(), std::shared_ptr<AssetWaitBase>(wait), get(i));
    --wait->mCount;
    if (wait->mCount <= 0) wait->mEnded();
    return std::move(wait);
}
USED void useWaits(std::shared_ptr<AssetWaitBase>* out, const int* count, const MessageGetter* const* get) {
    new (&out[0]) std::shared_ptr<AssetWaitBase>(waitForAll(count[0], *get[0]));
    new (&out[1]) std::shared_ptr<AssetWaitBase>(waitForAll(count[1], *get[1]));
}
}  // namespace engine
