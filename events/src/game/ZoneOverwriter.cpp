// Overrides which zone the player is in (name is a guess).
#include "game/World.h"

class ZoneOverwriterTypeId : public TypeId {
public:
    ZoneOverwriterTypeId() {}
    void _0() const override;  // 0x0800900
};

const TypeId& ZoneOverwriter::typeId() {
    static const ZoneOverwriterTypeId sType;  // 0x1cb22a8
    return sType;
}
