// build: lto layer_pointers.cpp
// Finds a layer of the user interface and locks it: one copy for each class of layer. The classes are only numbers here.
#include "actor/std.h"
#include "ui/Later.h"
#include "ui/LayerClasses.h"
#define USED __attribute__((used))
// Used by other functions too, so it stays a function.
#define CAST_KEPT(T) template <> MAKER std::shared_ptr<T> layerCast<T>(const std::shared_ptr<UiLayer>& p) { \
    T* layer = layerCast<T>(p.get(), UiLayer::type()); \
    return layer ? std::shared_ptr<T>(p, layer) : std::shared_ptr<T>(); \
}
CAST_KEPT(Layer15_2)
CAST_KEPT(Layere_2)
CAST_KEPT(Layer27_2)
// Not in the game: the callers.
template <int N, int How> void keep(void (*use)(void*)) { Locked<LayerClass<N, How>> layer = lockLayer<LayerClass<N, How>>(Screens::instance(), N); use(&layer); }
template <int N, int How> void keepKinds(int which, void (*use)(void*)) { auto layer = lockLayer<LayerClass<N, How>>(Screens::instance(), which); use(&layer); }
template <int N, int How> void keepAny(Screens& s, int kind, void (*use)(void*)) { auto layer = lockLayer<LayerClass<N, How>>(s, kind); use(&layer); }
template USED void keep<0x21, 1>(void (*)(void*));
template USED void keep<0x4, 1>(void (*)(void*));
template USED void keepKinds<0x100, 1>(int, void (*)(void*));
template USED void keep<0x11, 1>(void (*)(void*));
template USED void keep<0x3, 1>(void (*)(void*));
template USED void keep<0x28, 1>(void (*)(void*));
template USED void keep<0x1e, 1>(void (*)(void*));
template USED void keepKinds<0x101, 1>(int, void (*)(void*));
template USED void keep<0xd, 1>(void (*)(void*));
template USED void keep<0x2, 1>(void (*)(void*));
template USED void keep<0x2a, 1>(void (*)(void*));
template USED void keep<0x8, 1>(void (*)(void*));
template USED void keepAny<0x102, 0>(Screens&, int, void (*)(void*));
template USED void keepKinds<0x103, 0>(int, void (*)(void*));
template USED void keep<0x1d, 0>(void (*)(void*));
template USED void keep<0x24, 0>(void (*)(void*));
template USED void keep<0x1b, 0>(void (*)(void*));
template USED void keep<0x1c, 0>(void (*)(void*));
template USED void keep<0x5, 0>(void (*)(void*));
template USED void keep<0x6, 0>(void (*)(void*));
template USED void keep<0x29, 0>(void (*)(void*));
template USED void keep<0x15, 2>(void (*)(void*));
template USED void keep<0xe, 2>(void (*)(void*));
template USED void keep<0x27, 2>(void (*)(void*));
// family 0x016ecb0 _Z9lockLayerI10LayerClassILi33ELi1EEE6LockedIT_ER7Screensi
// family 0x07e7eb0 _Z9lockLayerI10LayerClassILi4ELi1EEE6LockedIT_ER7Screensi
// family 0x07e9eb0 _Z9lockLayerI10LayerClassILi256ELi1EEE6LockedIT_ER7Screensi
// family 0x07ec080 _Z9lockLayerI10LayerClassILi17ELi1EEE6LockedIT_ER7Screensi
// family 0x07ed8d0 _Z9lockLayerI10LayerClassILi3ELi1EEE6LockedIT_ER7Screensi
// family 0x07f1e00 _Z9lockLayerI10LayerClassILi40ELi1EEE6LockedIT_ER7Screensi
// family 0x082c150 _Z9lockLayerI10LayerClassILi30ELi1EEE6LockedIT_ER7Screensi
// family 0x098ff90 _Z9lockLayerI10LayerClassILi257ELi1EEE6LockedIT_ER7Screensi
// family 0x0e69610 _Z9lockLayerI10LayerClassILi13ELi1EEE6LockedIT_ER7Screensi
// family 0x0efe490 _Z9lockLayerI10LayerClassILi2ELi1EEE6LockedIT_ER7Screensi
// family 0x0f897f0 _Z9lockLayerI10LayerClassILi42ELi1EEE6LockedIT_ER7Screensi
// family 0x0f98890 _Z9lockLayerI10LayerClassILi8ELi1EEE6LockedIT_ER7Screensi
// family 0x07e2310 _Z9lockLayerI10LayerClassILi258ELi0EEE6LockedIT_ER7Screensi
// family 0x087edf0 _Z9lockLayerI10LayerClassILi29ELi0EEE6LockedIT_ER7Screensi
// family 0x0901050 _Z9lockLayerI10LayerClassILi36ELi0EEE6LockedIT_ER7Screensi
// family 0x0e78a80 _Z9lockLayerI10LayerClassILi27ELi0EEE6LockedIT_ER7Screensi
// family 0x0e79630 _Z9lockLayerI10LayerClassILi28ELi0EEE6LockedIT_ER7Screensi
// family 0x0e855f0 _Z9lockLayerI10LayerClassILi5ELi0EEE6LockedIT_ER7Screensi
// family 0x0eec6f0 _Z9lockLayerI10LayerClassILi6ELi0EEE6LockedIT_ER7Screensi
// family 0x0f890e0 _Z9lockLayerI10LayerClassILi41ELi0EEE6LockedIT_ER7Screensi
// family 0x0eebbd0 _Z9lockLayerI10LayerClassILi259ELi0EEE6LockedIT_ER7Screensi
// family 0x0ead920 _Z9lockLayerI10LayerClassILi21ELi2EEE6LockedIT_ER7Screensi
// family 0x0eec250 _Z9lockLayerI10LayerClassILi14ELi2EEE6LockedIT_ER7Screensi
// family 0x0f0dfa0 _Z9lockLayerI10LayerClassILi39ELi2EEE6LockedIT_ER7Screensi
// family 0x0eadb00 _ZNSt3__110shared_ptrI10LayerClassILi21ELi2EEED2Ev
// family 0x0eadf60 _Z9layerCastI10LayerClassILi21ELi2EEENSt3__110shared_ptrIT_EERKNS3_I7UiLayerEE
// family 0x0eadb60 _ZN6LockedI10LayerClassILi21ELi2EEED2Ev
