// nn::ui2d::Group and GroupContainer: named lists of panes of a layout.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
// 0x115e090 _ZN2nn4ui2d5GroupC2EPKNS0_8ResGroupEPNS0_4PaneE
Group::Group(const ResGroup* resource, Pane* root) : name(resource->name), userAllocated(false) {
    for (int i = 0; i < resource->paneCount; ++i) if (Pane* pane = root->FindPaneByName(resource->paneNames[i], true)) AppendPane(pane);
}

// 0x115e160 _ZN2nn4ui2d5Group10AppendPaneEPNS0_4PaneE
void Group::AppendPane(Pane* pane) { if (PaneLink* entry = Layout::NewObj<PaneLink>()) { entry->target = pane; paneList.push_back(*entry); } }

// 0x115e1b0 _ZN2nn4ui2d5GroupC2ERKS1_PNS0_4PaneE
Group::Group(const Group& other, Pane* root) : name(other.name), userAllocated(false) {
    if (root) for (auto it = other.paneList.begin(); it != other.paneList.end(); ++it) AppendPane(root->FindPaneByName(it->target->name, true));
    else for (auto it = other.paneList.begin(); it != other.paneList.end(); ++it) AppendPane(it->target);
}

// 0x115e2b0 _ZN2nn4ui2d5GroupD2Ev
// 0x115e320 _ZN2nn4ui2d5GroupD0Ev
Group::~Group() { for (auto it = paneList.begin(); it != paneList.end();) { auto current = it++; paneList.erase(current); Layout::FreeMemory(&*current); } }

// 0x115e3a0 _ZN2nn4ui2d14GroupContainerD2Ev
GroupContainer::~GroupContainer() {
    for (auto it = groups.begin(); it != groups.end();) {
        auto current = it++;
        groups.erase(current);
        if (!current->userAllocated) Layout::DeleteObj(&*current);
    }
}

// 0x115e440 _ZN2nn4ui2d14GroupContainer11AppendGroupEPNS0_5GroupE
void GroupContainer::AppendGroup(Group* group) { groups.push_back(*group); }

// 0x115e460 _ZNK2nn4ui2d14GroupContainer15FindGroupByNameEPKc
Group* GroupContainer::FindGroupByName(const char* name) const {
    for (auto it = groups.begin(); it != groups.end(); ++it) if (EqualsName(it->name, name, 32)) return &*it;
    return nullptr;
}
// 0x115e060 _ZN2nn4ui2d5GroupC2Ev
Group::Group() : name(""), userAllocated(false) {}
} }
