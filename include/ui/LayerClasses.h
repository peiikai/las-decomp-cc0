// The classes of layers that src/families/late/layer_locks.cpp uses. In the game each has a class of its own.
#pragma once
// How: 0 the destructor of its pointer goes into the callers at link time, 1 it stays a function, 2 the type check stays a function too.
template <int Kind, int How> struct LayerClass;
typedef LayerClass<0x21, 1> Layer21_1;
LAYER_POINTER(Layer21_1)
typedef LayerClass<0x4, 1> Layer4_1;
LAYER_POINTER(Layer4_1)
typedef LayerClass<0x100, 1> Layer100_1;
LAYER_POINTER(Layer100_1)
typedef LayerClass<0x11, 1> Layer11_1;
LAYER_POINTER(Layer11_1)
typedef LayerClass<0x3, 1> Layer3_1;
LAYER_POINTER(Layer3_1)
typedef LayerClass<0x28, 1> Layer28_1;
LAYER_POINTER(Layer28_1)
typedef LayerClass<0x1e, 1> Layer1e_1;
LAYER_POINTER(Layer1e_1)
typedef LayerClass<0x101, 1> Layer101_1;
LAYER_POINTER(Layer101_1)
typedef LayerClass<0xd, 1> Layerd_1;
LAYER_POINTER(Layerd_1)
typedef LayerClass<0x2, 1> Layer2_1;
LAYER_POINTER(Layer2_1)
typedef LayerClass<0x2a, 1> Layer2a_1;
LAYER_POINTER(Layer2a_1)
typedef LayerClass<0x8, 1> Layer8_1;
LAYER_POINTER(Layer8_1)
typedef LayerClass<0x102, 0> Layer102_0;
LAYER_POINTER(Layer102_0)
typedef LayerClass<0x103, 0> Layer103_0;
LAYER_POINTER(Layer103_0)
typedef LayerClass<0x1d, 0> Layer1d_0;
LAYER_POINTER(Layer1d_0)
typedef LayerClass<0x24, 0> Layer24_0;
LAYER_POINTER(Layer24_0)
typedef LayerClass<0x1b, 0> Layer1b_0;
LAYER_POINTER(Layer1b_0)
typedef LayerClass<0x1c, 0> Layer1c_0;
LAYER_POINTER(Layer1c_0)
typedef LayerClass<0x5, 0> Layer5_0;
LAYER_POINTER(Layer5_0)
typedef LayerClass<0x6, 0> Layer6_0;
LAYER_POINTER(Layer6_0)
typedef LayerClass<0x29, 0> Layer29_0;
LAYER_POINTER(Layer29_0)
typedef LayerClass<0x15, 2> Layer15_2;
LAYER_POINTER(Layer15_2)
typedef LayerClass<0xe, 2> Layere_2;
LAYER_POINTER(Layere_2)
typedef LayerClass<0x27, 2> Layer27_2;
LAYER_POINTER(Layer27_2)
template <int Kind, int How> struct LayerClass : UiLayer {};
