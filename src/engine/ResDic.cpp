// build: lto
// flags: -g
// Search in a dictionary of the SDK's resource files. In a file of its own: the loop was peeled before it was inlined.
#include "engine/ResDic.h"

namespace nn { namespace util {
__attribute__((always_inline)) const ResDic::Entry* ResDic::findEntry(const StringView& key) const noexcept {
    const Entry* parent = &mEntries[0];
    const Entry* child = &mEntries[parent->mChildren[0]];
    while (parent->mPosition < child->mPosition) {
        parent = child;
        child = &mEntries[parent->mChildren[Entry::getBit(key, parent->mPosition)]];
    }
    return child;
}
__attribute__((always_inline)) int ResDic::getIndex(const Entry* entry) const noexcept { return int(entry - &mEntries[1]); }
}}  // namespace nn::util
