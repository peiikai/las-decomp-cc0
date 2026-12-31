// nn::g3d: which parameters of a material changed. The class name is a guess.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn { namespace g3d {
// 0x1129600 _ZN2nn3g3d12DirtyFlagSet10InitializeEiiPvm
void DirtyFlagSet::Initialize(int bits, int buffers, void* memory, size_t memorySize) {
    bitCount = bits; wordCount = GetWordCount(bits); bufferCount = buffers;
    if (bits > 0) { words = static_cast<u32*>(memory); if (buffers == 1) { bufferWords = words; } else { bufferWords = words + wordCount; } } else { words = nullptr; bufferWords = nullptr; }
    isDirty = 0; dirtyBuffers = 0;
}
// 0x1129650 _ZN2nn3g3d12DirtyFlagSet5FlushEv
void DirtyFlagSet::Flush() {
    if (!(isDirty & 1)) { return; }
    if (bufferCount > 1 && bitCount > 0) { for (int i = 0; i < wordCount; ++i) { const u32 bits = words[i]; for (int j = 0; j < bufferCount; ++j) { bufferWords[wordCount * j + i] |= bits; } words[i] = 0; } }
    dirtyBuffers = 0xff; isDirty &= ~1;
}
} }  // namespace nn::g3d
