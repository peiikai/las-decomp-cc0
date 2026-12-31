#pragma once
// Makes an object with its own memory and hands it out as a shared pointer; T gets every argument as it was given. The name is a guess.
#include <memory>

template <class T, class... A> std::shared_ptr<T> create(const A&... arguments) { return std::shared_ptr<T>(new T(arguments...)); }
