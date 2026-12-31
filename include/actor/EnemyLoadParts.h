// Linked with an enemy that uses actor/EnemyLoadHere.h: what the game has in another source file. Names are guesses.
#pragma once
#define PARTS_FILE
#include "actor/EnemyLoadHere.h"

namespace per {
namespace ENEMY {
RowRef EnemyParams::find(const Name& name) const {
    const ParamFile* file = this->file.get();
    const Row* row = file->find(name, sizeof(Row));
    if (!row) return {};
    return RowRef(file->getBuffer(), row);
}
// The bodies below are only sketches, not checked against the game: the caller needs to see that they read the row and no more.
int readRow(const void* enemy, const Row* row, const std::shared_ptr<Clips>& clips, int part);
void fillFrom(NOESCAPE void* out, const void* enemy, const Row* row, int kind);
int kindOf(const std::shared_ptr<Clips>& clips);
#define KEEP __attribute__((noinline))
template <int N> KEEP BodySetup bodySetup(const void* enemy, RowRef row, const std::shared_ptr<Clips>& clips) { beforeClip(); BodySetup s(nullptr, nullptr); s.m_48 = readRow(enemy, row.row, clips, N); return s; }
template <int N> KEEP LinkSetup linkSetup(const void* enemy, RowRef row, const std::shared_ptr<Clips>& clips) { LinkSetup s; int kind = kindOf(clips); fillFrom(&s, enemy, row.row, kind + N); return s; }
KEEP ThrowSetup throwSetup(const void* enemy, RowRef row, const std::shared_ptr<Clips>& clips) { ThrowSetup s; int kind = kindOf(clips); fillFrom(&s, enemy, row.row, kind); return s; }
#undef KEEP
#define BODY(N) template BodySetup bodySetup<N>(const void*, RowRef, const std::shared_ptr<Clips>&);
#define LINK(N) template LinkSetup linkSetup<N>(const void*, RowRef, const std::shared_ptr<Clips>&);
BODY(1) BODY(2) BODY(3) BODY(4) BODY(5) LINK(6) LINK(7) LINK(8)
#undef BODY
#undef LINK
ModelSetup modelSetup(const void*, RowRef, const std::shared_ptr<Clips>& clips) {
    ModelSetup s; std::shared_ptr<ModelHere> copy = as<std::shared_ptr<ModelHere>>(clips); s.model = copy; return s;
}
}
}
