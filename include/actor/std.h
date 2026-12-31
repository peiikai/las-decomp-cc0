// libc++ as the game was built with it: its classes have no visibility of their own, so type information the compiler has
// to emit is local while imported functions still go through the import table. Include before any other libc++ header.
#pragma once
#pragma GCC visibility pop
#define _LIBCPP_DISABLE_VISIBILITY_ANNOTATIONS
#include <functional>
#include <memory>
#include <string>
#pragma GCC visibility push(hidden)
