// The factory's create() for two cameras and one other class (things.cpp has the items and characters). All names here are guesses.
// The functions that call the first two are longer than the ones here and still open (0x0bdaa0, 0x0823340); the calls below only make the code.
// build: lto
#include "actor/Thing.h"

namespace per {
struct Viewport;
struct alignas(16) MainCamera : Object { MainCamera(const PlacedArg& arg, const Viewport& view, int player); virtual ~MainCamera(); char _44[0x7a0 - 0x50]; };   // 0x00b5c50
struct alignas(16) EventCamera : Object { EventCamera(const PlacedArg& arg, int index); virtual ~EventCamera(); char _44[0x530 - 0x50]; };                       // 0x07dc6a0
struct Base : Object {                           // 0x001bdb0
    Base(const PlacedArg& arg); virtual ~Base();
    char _44[0xa4 - 0x44];
    unsigned short _a4_0 : 1, _a4_1 : 11, _a4_12 : 1, : 3;
    char _a6[0x2a8 - 0xa6];
};
struct alignas(16) Counted : Base {              // vtable 0x1c04c68
    void* _2a8 = nullptr; void* _2b0 = nullptr; int _2b8 = 0;
    Counted(const PlacedArg& arg) : Base(arg) { _a4_0 = 1; _a4_12 = 1; }
    virtual ~Counted();
};
}

// family 0x00be3e0 _ZN12ThingFactory6createIN3per10MainCameraEJNS1_8ViewportEiEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS5_I5WorldEERK4NameDpRKT0_
// family 0x00bf260 _ZN3per5buildINS_10MainCameraEJNS_8ViewportEiEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x00bf310 _ZN3per11buildSharedINS_10MainCameraEJNS_8ViewportEiEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
__attribute__((used)) void createMainCameras(std::shared_ptr<per::MainCamera>* out, const std::shared_ptr<World>& world, const per::Param* param, const Name& name, const per::Viewport& view, const int& player) {
    out[0] = ThingFactory::instance().create<per::MainCamera>(param, world, name, view, player);
    out[1] = ThingFactory::instance().create<per::MainCamera>(param, world, name, view, player);
}
// family 0x08238b0 _ZN12ThingFactory6createIN3per11EventCameraEJmEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS4_I5WorldEERK4NameDpRKT0_
// family 0x0823d60 _ZN3per5buildINS_11EventCameraEJmEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0823e10 _ZN3per11buildSharedINS_11EventCameraEJmEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
__attribute__((used)) void createEventCameras(std::shared_ptr<per::EventCamera>* out, const std::shared_ptr<World>& world, const per::Param* param, const Name& name, const size_t& index) {
    out[0] = ThingFactory::instance().create<per::EventCamera>(param, world, name, index);
    out[1] = ThingFactory::instance().create<per::EventCamera>(param, world, name, index);
}
// family 0x0bc74a0 _ZN12ThingFactory6createIN3per7CountedEJEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS4_I5WorldEERK4NameDpRKT0_
// family 0x0bc79f0 _ZN3per11buildSharedINS_7CountedEJEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
// family 0x0bc7950 _ZN3per5buildINS_7CountedEJEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0bc7370 _Z13createCountedRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
__attribute__((used)) std::shared_ptr<Object> createCounted(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = ThingFactory::instance();
    return factory.create<per::Counted>(param, world, Name(per::nameOf(param).name));
}
