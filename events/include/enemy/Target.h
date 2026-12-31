#pragma once
#include <memory>
#include "event/EventActor.h"
#include "nn/Vector3f.h"

// What an enemy is after, and where it was seen. All names are ours.
struct Target {
    bool isAlive() const;                                                     // 0x0765020
    bool isNear(const nn::util::Vector3f& position, float radius) const;  // 0x07c5810, the height does not count

    std::weak_ptr<event::ActorBase> mObject;  // 0x00
    nn::util::Vector3f mPosition;        // 0x10
};
