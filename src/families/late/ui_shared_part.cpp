// In a source of its own: it is put into its users at link time, so its two pointers are cleared apart from the other members.
#include "actor/std.h"
#include "ui/LayoutPart.h"
namespace ui {
SharedPart::SharedPart(const StringView& file) : LayoutPart(file) {}
Mark::Mark(const StringView& file) : SharedPart(file) {}
}
