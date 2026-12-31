// build: lto
// The lists of a flow file (.msbf): for every number the text and the file it comes from.
#include <memory>
#include <vector>
#include "engine/MessageFile.h"

#define USED __attribute__((used))

namespace engine {
// The same for a file and its project.
struct MessageFilePair {
    void reset() {
        mTexts.reset();
        mProject.reset();
    }
    std::shared_ptr<class MessagePending> mTexts;
    std::shared_ptr<MessageProject> mProject;
};
// 0x10ad4e0 _ZN6engine10resetPairsEPNS_15MessageFilePairES1_
USED __attribute__((noinline)) void resetPairs(MessageFilePair* first, MessageFilePair* last) {
    for (; first != last; ++first) first->reset();
}
USED void usePairs(std::vector<MessagePair>& pairs, size_t count) {
    pairs.resize(count);
    void (std::vector<MessagePair>::*volatile resize)(size_t) = &std::vector<MessagePair>::resize;    // keeps it as a function
    (pairs.*resize)(count);
    pairs.shrink_to_fit();
    pairs.shrink_to_fit();
}
}  // namespace engine

// 0x10ac040 _ZNSt3__16vectorIN6engine11MessagePairENS_9allocatorIS2_EEE6resizeEm
// 0x10ac1f0 _ZNSt3__16vectorIN6engine11MessagePairENS_9allocatorIS2_EEE8__appendEm
// 0x10ac4a0 _ZNSt3__16vectorIN6engine11MessagePairENS_9allocatorIS2_EEE13shrink_to_fitEv
