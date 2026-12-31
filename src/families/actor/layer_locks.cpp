// Finds a layer of the user interface by its number and keeps it locked. Each layer has its own copy (lockBossLayer in actor/Ui.h is
// the one for layer 33). Names are guesses, the numbers are from the game.
// build: lto ../lib/types.cpp
#include "actor/std.h"

namespace per { template <int ID> struct LayerOf; template <int ID> struct RareLayer; }
namespace std { inline namespace __1 {
// The pointers of the layers that are used in more than one place.
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<2>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<3>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<4>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<8>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<13>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<17>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<30>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<33>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<per::LayerOf<40>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
}}
#include "actor/Layers.h"

namespace per {
template <class T> __attribute__((used)) bool isShown() { return lockLayer<T>(UiManager::instance()).mLayer != nullptr; }                  // some users
template <class T> __attribute__((used)) long usersOf() { return lockLayer<T>(UiManager::instance()).mLayer.use_count(); }
#define LAYER(T) template bool isShown<T>(); template long usersOf<T>();
LAYER(LayerOf<2>) LAYER(LayerOf<3>) LAYER(LayerOf<4>) LAYER(LayerOf<8>) LAYER(LayerOf<13>) LAYER(LayerOf<17>) LAYER(LayerOf<30>) LAYER(LayerOf<33>) LAYER(LayerOf<40>) 
LAYER(RareLayer<5>) LAYER(RareLayer<27>) LAYER(RareLayer<28>) LAYER(RareLayer<29>) LAYER(RareLayer<34>) LAYER(RareLayer<41>) 

// The same with the number as an argument.
template <int N> struct AnyLayer : Layer {};
template <class T> __attribute__((noinline)) Locked<T> lockLayer(UiManager& ui, int id) {
    const std::list<std::shared_ptr<Layer>>& layers = ((Layers&)ui).mLayers;
    for (auto it = layers.begin(); layers.end() != it; ++it)                              // in this order in the game
        if ((*it)->id() == id) return Locked<T>(layerCast<T>(*it));
    return Locked<T>();
}
template <class T> __attribute__((used)) bool isShown(UiManager& ui, int id) { return lockLayer<T>(ui, id).mLayer || lockLayer<T>(ui, id + 1).mLayer; }
template bool isShown<AnyLayer<0>>(UiManager&, int); template bool isShown<AnyLayer<1>>(UiManager&, int); template bool isShown<AnyLayer<2>>(UiManager&, int);
template bool isShown<AnyLayer<3>>(UiManager&, int); template bool isShown<AnyLayer<4>>(UiManager&, int);
}
// family 0x016ecb0 _ZN3per9lockLayerINS_7LayerOfILi33EEEEENS_6LockedIT_EER9UiManager
// family 0x07e7eb0 _ZN3per9lockLayerINS_7LayerOfILi4EEEEENS_6LockedIT_EER9UiManager
// family 0x07ec080 _ZN3per9lockLayerINS_7LayerOfILi17EEEEENS_6LockedIT_EER9UiManager
// family 0x07ed8d0 _ZN3per9lockLayerINS_7LayerOfILi3EEEEENS_6LockedIT_EER9UiManager
// family 0x07f1e00 _ZN3per9lockLayerINS_7LayerOfILi40EEEEENS_6LockedIT_EER9UiManager
// family 0x082c150 _ZN3per9lockLayerINS_7LayerOfILi30EEEEENS_6LockedIT_EER9UiManager
// family 0x0e69610 _ZN3per9lockLayerINS_7LayerOfILi13EEEEENS_6LockedIT_EER9UiManager
// family 0x0efe490 _ZN3per9lockLayerINS_7LayerOfILi2EEEEENS_6LockedIT_EER9UiManager
// family 0x0f98890 _ZN3per9lockLayerINS_7LayerOfILi8EEEEENS_6LockedIT_EER9UiManager
// family 0x0809e80 _ZN3per9lockLayerINS_9RareLayerILi34EEEEENS_6LockedIT_EER9UiManager
// family 0x087edf0 _ZN3per9lockLayerINS_9RareLayerILi29EEEEENS_6LockedIT_EER9UiManager
// family 0x0e78a80 _ZN3per9lockLayerINS_9RareLayerILi27EEEEENS_6LockedIT_EER9UiManager
// family 0x0e79630 _ZN3per9lockLayerINS_9RareLayerILi28EEEEENS_6LockedIT_EER9UiManager
// family 0x0e855f0 _ZN3per9lockLayerINS_9RareLayerILi5EEEEENS_6LockedIT_EER9UiManager
// family 0x0f890e0 _ZN3per9lockLayerINS_9RareLayerILi41EEEEENS_6LockedIT_EER9UiManager
// family 0x07e2310 _ZN3per9lockLayerINS_8AnyLayerILi0EEEEENS_6LockedIT_EER9UiManageri
// family 0x082d510 _ZN3per9lockLayerINS_8AnyLayerILi1EEEEENS_6LockedIT_EER9UiManageri
// family 0x0846e20 _ZN3per9lockLayerINS_8AnyLayerILi2EEEEENS_6LockedIT_EER9UiManageri
// family 0x0e85d90 _ZN3per9lockLayerINS_8AnyLayerILi3EEEEENS_6LockedIT_EER9UiManageri
// family 0x0eebf90 _ZN3per9lockLayerINS_8AnyLayerILi4EEEEENS_6LockedIT_EER9UiManageri
