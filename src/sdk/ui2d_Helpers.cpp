// nn::ui2d: small helpers for the size of constants and for names joined with '%'. All names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
#include "sdk/gfx.h"
#include <string.h>
namespace nn { namespace ui2d { namespace vg {
// 0x1174910 _ZN2nn4ui2d2vg14GetAlignedSizeEPNS_3gfx6DeviceEim
size_t GetAlignedSize(gfx::Device* device, int access, size_t size) {
    gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(size); info.GetAccess() = access; const size_t alignment = gfx::detail::Buffer::GetBufferAlignment(reinterpret_cast<gfx::detail::Device*>(device), info); return (size + alignment - 1) & -alignment;
}
struct NameList { UNKNOWN(0, 0x50); const char* names[1]; };
// 0x11749c0 _ZN2nn4ui2d2vg17GetJoinedNameSizeERKNS1_8NameListEi
size_t GetJoinedNameSize(const NameList& list, int count) { size_t size = 0; for (int i = 0; i < count; ++i) { size += strlen(list.names[i]) + 1; } return size; }
// 0x1174a20 _ZN2nn4ui2d2vg9JoinNamesEPcmRKNS1_8NameListEi
void JoinNames(char* out, size_t size, const NameList& list, int count) {
    for (int i = 0; i < count; ++i) { const char* name = list.names[i]; const size_t length = strlen(name); memcpy(out, name, length); out += length; *out++ = '%'; }
    out[-1] = '\0';
}
} } }
