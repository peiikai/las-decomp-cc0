// build: lto
// Message files as assets: how a handle gives the file.
#include "engine/AssetCast.h"
#include "engine/MessageFile.h"

#define USED __attribute__((used))

namespace engine {
// 0x10adb80 _ZN6engine15getMessageTextsERKNS_11AssetHandleE
__attribute__((noinline)) std::shared_ptr<MessageTexts> getMessageTexts(const AssetHandle& handle) { return getAsset<MessageTexts>(handle); }
USED void useMessageTexts(std::shared_ptr<MessageTexts>* out, const AssetHandle* const* handle) {
    new (&out[0]) std::shared_ptr<MessageTexts>(getMessageTexts(*handle[0]));
    new (&out[1]) std::shared_ptr<MessageTexts>(getMessageTexts(*handle[1]));
}
}  // namespace engine
