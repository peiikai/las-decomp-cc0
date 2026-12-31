// Where a thing stands in front of the cell of the map its owner is in: the cell's place plus one and a half steps ahead. Names are guesses.
#include "actor/Matrix.h"

struct Placement { Lanes mPosition, mRotation, mScale; };
extern Placement gDefaultPlacement;                                                       // 0x1cc6e10
struct Transform {
    void updateWorld();                                                                   // 0x0fb63e0
    const Placement& fresh() noexcept { if (mDirty) updateWorld(); return mWorld; }
    char _0[0xb0];
    Placement mWorld;                                                                     // 0xb0
    bool mDirty;                                                                          // 0xe0
};
struct Cell {
    static Cell at(const Lanes& position);                                                // 0x091d1d0
    Lanes place() const;                                                                  // 0x091d300
    int mX, mLevel, mZ;
};
namespace per {
inline const Placement& worldOf(Transform* transform) { if (!transform) return gDefaultPlacement; return transform->fresh(); }
Lanes placeAhead(Transform* transform, const Lanes& rotation) {
    Cell cell = Cell::at(worldOf(transform).mPosition);
    Lanes place = cell.place();
    return place + rotate(rotation, nn::util::Vector3f::ConstantUnitZ.mValue * 1.5f);
}
}
// family 0x0329970 _ZN3per10placeAheadEP9TransformRK13__Float32x4_t
