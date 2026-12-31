// nn::atk::detail::GroupFile and its reader: several files of a sound archive in one. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_GroupFile.h"
namespace nn { namespace atk { namespace detail {
// 0x10eb470 _ZNK2nn3atk6detail15GroupFileReader25ReadGroupItemLocationInfoEPNS1_21GroupItemLocationInfoEj
bool GroupFileReader::ReadGroupItemLocationInfo(GroupItemLocationInfo* info, u32 index) const {
    if (infoBlock == nullptr) { return false; }
    const GroupFile::GroupItemInfo* item = infoBlock->GetGroupItemInfo(index); if (item == nullptr) { return false; }
    info->fileId = item->fileId; info->address = item->GetFileLocation(fileBlock); return true;
}
// 0x10eb4e0 _ZNK2nn3atk6detail15GroupFileReader19GetGroupItemExCountEv
u32 GroupFileReader::GetGroupItemExCount() const { if (infoExBlock == nullptr) { return 0; } return infoExBlock->GetGroupItemInfoExCount(); }
// 0x10eb500 _ZNK2nn3atk6detail15GroupFileReader19ReadGroupItemInfoExEPNS1_9GroupFile15GroupItemInfoExEj
bool GroupFileReader::ReadGroupItemInfoEx(GroupFile::GroupItemInfoEx* info, u32 index) const {
    if (infoExBlock == nullptr) { return false; }
    const GroupFile::GroupItemInfoEx* item = infoExBlock->GetGroupItemInfoEx(index); if (item == nullptr) { return false; }
    *info = *item; return true;
}
} } }
