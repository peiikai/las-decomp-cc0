// The layers of the user interface and how they are locked while they are used. Names are guesses, offsets are from the game.
#pragma once
#include <list>
#include "actor/std.h"
#include "actor/Ui.h"

namespace per {
// A layer. It has the game's type check, but is no Object; the check asks for this class whatever the layer is.
struct Layer {
    virtual bool isKindOf(const Type& t) const;          // 0x00
    virtual const Type& getType() const;
    virtual ~Layer();                                    // 0x10
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual int id();                                    // 0x60
    static const Type& type() { return TypeOf<Layer>::get(); }
};
template <int ID> struct LayerOf : Layer { static const int cId = ID; };
template <int ID> struct RareLayer : Layer { static const int cId = ID; };
template <class T> std::shared_ptr<T> layerCast(const std::shared_ptr<Layer>& p) {                // dynamicPointerCast of lib/actor.h
    Layer* layer = p.get();
    const Type& type = T::type();
    if (layer && layer->isKindOf(type)) return std::shared_ptr<T>(p, static_cast<T*>(layer));
    return std::shared_ptr<T>();
}
struct Layers {                                          // UiManager of actor/Ui.h
    char _0[0x950];
    std::list<std::shared_ptr<Layer>> mLayers;           // 0x950
};

template <class T> struct Locked {
    Locked() : mLock(UiShared::instance().mMutex) {}
    Locked(const std::shared_ptr<T>& layer) : mLock(UiShared::instance().mMutex), mLayer(layer) {}
    Locked(Locked&&) = default;
    virtual ~Locked() {}
    std::shared_ptr<T> layer() const { return mLayer; }
    std::unique_lock<std::recursive_mutex> mLock;        // 0x08
    std::shared_ptr<T> mLayer;                           // 0x18
};
template <class T> __attribute__((noinline)) Locked<T> lockLayer(UiManager& ui) {
    for (const auto& layer : ((Layers&)ui).mLayers)
        if (layer->id() == T::cId) return Locked<T>(layerCast<T>(layer));
    return Locked<T>();
}
}
