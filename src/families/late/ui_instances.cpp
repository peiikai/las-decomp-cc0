// The single objects of the user interface, in a source of their own: their users are inlined into each other first and get these later, at link time.
#include "actor/std.h"
#include "ui/Manager.h"
namespace ui {
Resources& Resources::instance() {
    static Resources sInstance;
    return sInstance;
}
}
