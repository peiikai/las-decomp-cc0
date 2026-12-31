// A part of ../bosses/eyegore_figure.cpp in a file of its own: it is inlined when the files are linked.
#include "actor/EyegoreFigure.h"

namespace per { namespace eyegore {
inline bool isStanding(std::shared_ptr<Asked> model) { return model && !(model->mFlags & 0x40000000); }
void showWhenSet(const std::shared_ptr<Figured>& model) {
    const bool alive = isStanding(model);
    if (alive && Settings::instance().m_15e0) ((Shown*)model.get())->show(true);
}
}}
