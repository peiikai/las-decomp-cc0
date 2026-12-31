// The actors of the loaded level files by their number. All names are guesses.
// level: O3
#include <memory>
#include <unordered_map>
#include "game/World.h"

struct Scene;
extern std::unordered_map<uint64_t, std::shared_ptr<Actor>>* gActorsById;  // 0x1cb2d00

// The scene is not used.
// 0x08f8200 _Z13findActorByIdmRKNSt3__110shared_ptrI5SceneEE
std::shared_ptr<Actor> findActorById(uint64_t id, const std::shared_ptr<Scene>& scene) {
    auto found = gActorsById->find(id);
    if (found == gActorsById->end()) return nullptr;
    return found->second;
}
