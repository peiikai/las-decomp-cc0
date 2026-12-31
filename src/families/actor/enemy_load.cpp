// Sets up the parts of an enemy from its row in the parameter file.
// build: lto enemy_setup.cpp
#include "actor/EnemyParams.h"

EnemyParams* EnemyParams::sInstance;

inline void Enemy::setUpParts(const RowRef& row, const std::shared_ptr<Model>& model) {
    mBody.setUp(bodySetup<1>(this, row, model));                // 0x0026000
    mBody2.setUp(bodySetup<2>(this, row, model));               // 0x00268f0
    mBody3.setUp(bodySetup<3>(this, row, model));               // 0x0026ff0
    mBody4.setUp(bodySetup<4>(this, row, model));               // 0x00276f0
    mBody5.setUp(bodySetup<5>(this, row, model));               // 0x0027df0
    mLinks.setUp(linkSetup<6>(this, row, model));               // 0x00282c0
    mLinks2.setUp(linkSetup<7>(this, row, model));              // 0x0028760
    mThrow.setUp(throwSetup(this, row, model));                 // 0x0028bc0
    mCarry.setUp(carrySetup(this, row, model));               // 0x00290c0
    mModel.setUp(modelSetup(this, row, model));
}

// family 0x01b5770 _ZN5Enemy4loadERK4NameRKNSt3__110shared_ptrI5ModelEE
__attribute__((used)) void Enemy::load(const Name& name, const std::shared_ptr<Model>& model) {
    RowRef row = EnemyParams::instance().find(name);
    if (row.row) setUpParts(row, model);
}
