// The base classes of the parts of a screen with their own sizes (ui/Part.h gives them 0x18 bytes more). Names are guesses.
#pragma once
#include "ui/Part.h"
namespace ui {
// The game's own size of the base class.
struct LayoutPart : std::enable_shared_from_this<LayoutPart> {
    LayoutPart(const StringView& file, int layer = -1, bool a = false, bool b = true);     // 0x0e591d0
    virtual ~LayoutPart();
    char _18[0x60];
};
struct SharedPart : LayoutPart {
    explicit SharedPart(const StringView& file);
    ~SharedPart() override;
    std::shared_ptr<Screen> m78;
};
struct Mark : SharedPart {
    explicit Mark(const StringView& file);
    ~Mark() override;
    void* m88 = nullptr;                            // belongs to m78, together an Animation
    Animation m90, ma8;
    bool mc0 = false, mc1 = false, mc2 = false, mc3 = false, mc4 = false, mc5 = false, mc6 = false;
    int mc8 = 0;
    bool mcc = false;
};
}
