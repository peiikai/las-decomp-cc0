#pragma once
#include <memory>

// Created on first use. The original layout (creation code after the return) comes from the profile: config/profile.csv.
template <class T>
struct Singleton {
    static T& instance() {
        if (!T::sInstance) T::sInstance.reset(new T);
        return *T::sInstance;
    }
};
