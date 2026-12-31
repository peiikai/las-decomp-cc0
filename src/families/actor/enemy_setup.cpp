// Linked with enemy_load.cpp: what the game has in another source file.
#include "actor/EnemyParams.h"

RowRef EnemyParams::find(const Name& name) const {
    const ParamFile* file = this->file.get();
    const Row* row = file->find(name, sizeof(Row));
    if (!row) return {};
    return RowRef(file->getBuffer(), row);
}

// The bodies below are only sketches, not checked against the game: the caller needs to see that they read the row and no more.
int read(const Enemy*, const Row*, const std::shared_ptr<Model>&, int);
void fill(void*, const Enemy*, const Row*, int);
int kind(const std::shared_ptr<Model>&);
#define KEEP __attribute__((noinline))
template <int N> KEEP BodySetup bodySetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m) { BodySetup s; s._8[0x68] = read(e, r.row, m, N); return s; }
template <int N> KEEP LinkSetup linkSetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m) { LinkSetup s; int k = kind(m); fill(&s, e, r.row, k); return s; }
KEEP LinkSetup carrySetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m) { LinkSetup s; int k = kind(m); fill(&s, e, r.row, k); return s; }
KEEP ThrowSetup throwSetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m) { ThrowSetup s; int k = kind(m); fill(&s, e, r.row, k); return s; }
template BodySetup bodySetup<1>(const Enemy*, RowRef, const std::shared_ptr<Model>&);
template BodySetup bodySetup<2>(const Enemy*, RowRef, const std::shared_ptr<Model>&);
template BodySetup bodySetup<3>(const Enemy*, RowRef, const std::shared_ptr<Model>&);
template BodySetup bodySetup<4>(const Enemy*, RowRef, const std::shared_ptr<Model>&);
template BodySetup bodySetup<5>(const Enemy*, RowRef, const std::shared_ptr<Model>&);
template LinkSetup linkSetup<6>(const Enemy*, RowRef, const std::shared_ptr<Model>&);
template LinkSetup linkSetup<7>(const Enemy*, RowRef, const std::shared_ptr<Model>&);

ModelSetup modelSetup(const Enemy*, RowRef, const std::shared_ptr<Model>& m) {
    ModelSetup s; std::shared_ptr<Model> t = m; s.model = t; return s;
}
