// build: lto MessageBinary.cpp
// The order of the texts of a conversation (.msbf).
#include "engine/MessageBinary.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x10abbc0 _ZN6engine17MessageFlowBinary6createEPKc
USED MessageFlowBinary* MessageFlowBinary::create(const char* file) {
    MessageFlowBinary* p = static_cast<MessageFlowBinary*>(sMessageHeap->allocate(sizeof(MessageFlowBinary)));
    p->mFile = file;
    p->readBlocks();
    p->mNodes = p->findBlock("FLW3");
    p->mNames = p->findBlock("FEN1");
    p->mReferences = p->findBlock("REF1");
    return p;
}

}  // namespace engine
