// level: O3 no-exceptions
// flags: -g
// nn::ui2d: makes a pane from its block. Names are guesses.
#include <new>
#include "sdk/ui2d_SmallPanes.h"
#include "sdk/ui2d_Window.h"
namespace nn { namespace ui2d {
// 0x1154c40 _ZN2nn4ui2d11PaneFactory10CreatePaneEPNS0_11BuildResultEPNS_3gfx6DeviceEjPKvS8_RKNS0_11BuildArgSetE
Pane* PaneFactory::CreatePane(BuildResult* result, gfx::Device* device, u32 kind, const void* block, const void* property, const BuildArgSet& args) {
    Pane* pane = nullptr;
    switch (kind) {
    case '1nap': { void* p = Layout::AllocateMemory(sizeof(Pane), 0x10); pane = p != nullptr ? new (p) Pane(result, device, static_cast<const ResPane*>(block), args) : nullptr; break; }
    case '1cip': { void* p = Layout::AllocateMemory(sizeof(Picture), 0x10); pane = p != nullptr ? new (p) Picture(result, device, static_cast<const ResPicture*>(block), static_cast<const ResPicture*>(property), args) : nullptr; break; }
    case '1txt': { TextBox::StringArg string; void* p = Layout::AllocateMemory(sizeof(TextBox), 0x10); TextBox* box = p != nullptr ? new (p) TextBox(result, device, &string, static_cast<const ResTextBox*>(block), static_cast<const ResTextBox*>(property), args) : nullptr; box->BuildString(result, device, args, string); pane = box; break; }
    case '1dnw': { void* p = Layout::AllocateMemory(sizeof(Window), 0x10); pane = p != nullptr ? new (p) Window(result, device, static_cast<const ResWindow*>(block), static_cast<const ResWindow*>(property), args) : nullptr; break; }
    case '1dnb': { void* p = Layout::AllocateMemory(sizeof(Bounding), 0x10); pane = p != nullptr ? new (p) Bounding(static_cast<const ResPane*>(block), static_cast<const ResPane*>(property), args) : nullptr; break; }
    case '1tpc': { void* p = Layout::AllocateMemory(sizeof(CapturePane), 0x10); pane = p != nullptr ? new (p) CapturePane(static_cast<const ResPane*>(block), static_cast<const ResPane*>(property), args) : nullptr; break; }
    case '1trp': { void* p = Layout::AllocateMemory(sizeof(Parts), 0x10); pane = p != nullptr ? new (p) Parts(static_cast<const ResPane*>(block), static_cast<const ResPane*>(property), args) : nullptr; break; }
    case '1ila': { void* p = Layout::AllocateMemory(sizeof(AlignmentPane), 0x10); pane = p != nullptr ? new (p) AlignmentPane(static_cast<const ResAlignment*>(block), args) : nullptr; break; }
    case '1rcs': { void* p = Layout::AllocateMemory(sizeof(Scissor), 0x10); pane = p != nullptr ? new (p) Scissor(static_cast<const ResPane*>(block), args) : nullptr; break; }
    }
    return pane;
}
// 0x1154f10 _ZN2nn4ui2d11PaneFactory8CopyPaneEPKNS0_4PaneEPNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_17RenderTargetStackE
Pane* PaneFactory::CopyPane(const Pane* pane, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) {
    if (const Picture* source = DynamicCast<const Picture>(pane)) { void* p = Layout::AllocateMemory(sizeof(Picture), 0x10); return p != nullptr ? new (p) Picture(*source, device, layout, stack) : nullptr; }
    if (const TextBox* source = DynamicCast<const TextBox>(pane)) { void* p = Layout::AllocateMemory(sizeof(TextBox), 0x10); return p != nullptr ? new (p) TextBox(*source, device, layout, stack) : nullptr; }
    if (const Window* source = DynamicCast<const Window>(pane)) { void* p = Layout::AllocateMemory(sizeof(Window), 0x10); return p != nullptr ? new (p) Window(*source, device, layout, stack) : nullptr; }
    if (const Bounding* source = DynamicCast<const Bounding>(pane)) { void* p = Layout::AllocateMemory(sizeof(Bounding), 0x10); return p != nullptr ? new (p) Bounding(*source) : nullptr; }
    if (const CapturePane* source = DynamicCast<const CapturePane>(pane)) { void* p = Layout::AllocateMemory(sizeof(CapturePane), 0x10); return p != nullptr ? new (p) CapturePane(*source) : nullptr; }
    if (const Scissor* source = DynamicCast<const Scissor>(pane)) { void* p = Layout::AllocateMemory(sizeof(Scissor), 0x10); return p != nullptr ? new (p) Scissor(*source) : nullptr; }
    if (const AlignmentPane* source = DynamicCast<const AlignmentPane>(pane)) { void* p = Layout::AllocateMemory(sizeof(AlignmentPane), 0x10); return p != nullptr ? new (p) AlignmentPane(*source) : nullptr; }
    if (const Parts* source = DynamicCast<const Parts>(pane)) { void* p = Layout::AllocateMemory(sizeof(Parts), 0x10); return p != nullptr ? new (p) Parts(*source) : nullptr; }
    void* p = Layout::AllocateMemory(sizeof(Pane), 0x10); return p != nullptr ? new (p) Pane(*pane) : nullptr;
}
// 0x1155790 _ZN2nn4ui2d11PaneFactory9ClonePaneEPKNS0_4PaneEPNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_17RenderTargetStackE
Pane* PaneFactory::ClonePane(const Pane* pane, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) {
    Pane* copy = CopyPane(pane, device, layout, stack); for (auto it = pane->children.begin(); it != pane->children.end(); ++it) { copy->AppendChild(ClonePane(&*it, device, layout, stack)); }
    return copy;
}
// 0x1155830 _ZN2nn4ui2d11PaneFactory13ClonePaneTreeEPKNS0_4PaneEPNS0_6LayoutEPNS_3gfx6DeviceES6_PNS0_17RenderTargetStackE
Pane* PaneFactory::ClonePaneTree(const Pane* pane, Layout* partsLayout, gfx::Device* device, Layout* layout, RenderTargetStack* stack) {
    Pane* copy;
    if (const Parts* parts = DynamicCast<const Parts>(pane)) {
        if (partsLayout != nullptr) { void* p = Layout::AllocateMemory(sizeof(Parts), 0x10); Parts* made = p != nullptr ? new (p) Parts(*parts) : nullptr; made->layout = partsLayout; copy = made; }
        else {
            Layout* made; const PartLayout* source = DynamicCast<const PartLayout>(parts->layout); PartLayout* owner = DynamicCast<PartLayout>(layout);
            if (owner != nullptr && source != nullptr) { void* p = Layout::AllocateMemory(sizeof(PartLayout), 0x10); made = p != nullptr ? new (p) PartLayout(device, *source, owner, parts->name, stack) : nullptr; }
            else { const Layout* from = parts->layout; void* p = Layout::AllocateMemory(sizeof(Layout), 0x10); made = static_cast<Layout*>(p); if (p != nullptr) { new (p) Layout(device, *from, layout, nullptr, stack); } }
            static_cast<Parts*>(made->rootPane)->layout = made; return made->rootPane;
        }
    } else { copy = CopyPane(pane, device, layout, stack); }
    for (auto it = pane->children.begin(); it != pane->children.end(); ++it) { copy->AppendChild(ClonePaneTree(&*it, nullptr, device, layout, stack)); }
    return copy;
}
} }  // namespace nn::ui2d
