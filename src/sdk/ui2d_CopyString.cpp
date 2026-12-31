// level: O3 no-exceptions
// flags: -g
// nn::ui2d: a copy of a name in memory of the layout library.
#include <string.h>
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
// 0x1175010 _ZN2nn4ui2d10CopyStringEPKc
char* CopyString(const char* text) { const size_t size = strlen(text) + 1; char* copy = static_cast<char*>(Layout::AllocateMemory(size)); strncpy(copy, text, size); return copy; }
} }  // namespace nn::ui2d
