#pragma once
#include <memory>
#include "util/TypeInfo.h"

// The object as a T if it is one, otherwise nothing.
template <class T, class From>
static inline std::shared_ptr<T> castTo(std::shared_ptr<From> object) {
    const TypeInfo* type = T::staticTypeInfo();
    if (object && object->isType(type)) return std::static_pointer_cast<T>(object);
    return nullptr;
}
