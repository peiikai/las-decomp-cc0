// level: O3 no-exceptions
// flags: -g
// nn::ui2d::AnimResource: the blocks of an animation file.
#include <string.h>
#include "sdk/base.h"
#include "sdk/ui2d.h"
namespace nn { namespace util { int SNPrintf(char* out, size_t size, const char* format, ...); } }
namespace nn { namespace ui2d {
struct ResAnimationFile { u32 signature; u16 byteOrder, headerSize; u32 version, size; u16 blockCount; };       // 0, 6, 0x10
struct ResBlockHeader { u32 kind, size; };
inline bool CheckSignature(u32 signature, u32 expected) {
    if (signature == expected) { return true; } char message[0x100];
    util::SNPrintf(message, sizeof(message), "Signature check failed ('%c%c%c%c' must be '%c%c%c%c').", signature >> 24, signature >> 16 & 0xff, signature >> 8 & 0xff, signature & 0xff, expected >> 24, expected >> 16 & 0xff, expected >> 8 & 0xff, expected & 0xff); return false;
}
// 0x114eeb0 _ZN2nn4ui2d12AnimResource3SetEPKv
void AnimResource::Set(const void* resource) {
    memset(this, 0, sizeof(*this));
    const ResAnimationFile* header = static_cast<const ResAnimationFile*>(resource); CheckSignature(header->signature, 0x4e414c46); file = resource;
    const ResBlockHeader* p = reinterpret_cast<const ResBlockHeader*>(static_cast<const u8*>(resource) + header->headerSize);
    for (int i = 0; i < header->blockCount; ++i) {
        switch (p->kind) { case 0x31746170: tag = reinterpret_cast<const ResAnimationTagBlock*>(p); break; case 0x31686170: share = reinterpret_cast<const ResAnimationShareBlock*>(p); break; case 0x31696170: block = reinterpret_cast<const ResAnimationBlock*>(p); break; }
        p = reinterpret_cast<const ResBlockHeader*>(reinterpret_cast<const u8*>(p) + p->size);
    }
}
inline u16 CountAnimations(Pane* pane, const ResAnimationBlock* const& block, bool recursive) {
    if (block == nullptr || block->animContCount == 0) { return 0; } u16 count = 0; const u32* offsets = block->GetContentOffsets();
    for (int i = 0; i < block->animContCount; ++i) { const ResAnimationContent* content = block->GetContent(offsets[i]); if (content->type == 0) { if (pane->FindPaneByName(content->name, recursive)) { ++count; } } else { if (pane->FindMaterialByName(content->name, recursive)) { ++count; } } } return count;
}
// 0x114f070 _ZNK2nn4ui2d12AnimResource23CalculateAnimationCountEPNS0_5GroupEb
u16 AnimResource::CalculateAnimationCount(Group* group, bool recursive) const {
    u16 total = 0; for (util::IntrusiveList<PaneLink, 0>::iterator it = group->paneList.begin(); it != group->paneList.end(); ++it) { total += CountAnimations(it->target, block, recursive); } return total;
}
} }  // namespace nn::ui2d
