// The models of grass that grows on the ground. Names are guesses; the texts are from the game.
// build: lto
#include "actor/ModelParts.h"
#define USED __attribute__((used))

namespace per {
// Something that holds the file. The compiler must not know its type (it would pass the file itself then), so perhaps it is a storage of plain bytes.
struct Held { const Archive* get() const { return *(const Archive* const*)mFile; } alignas(8) char mFile[16]; };
struct Field : Node { char _88[0x130 - 0x88]; const Archive* mArchive; };                               // 0x130
template <int N> struct Ground : PartOf<N> {};                                                          // many models drawn at once: guess
struct GroundPlace;
template <int N> void createGroundInto(NOESCAPE std::shared_ptr<Ground<N>>* out, Node* parent, const Name& name, const std::shared_ptr<GroundPlace>& before, const ModelSource& source, const int& count, const int& kind, const std::weak_ptr<Object>& world);
template <int N> MAKER std::shared_ptr<Ground<N>> createGround(Node* parent, const Name& name, const std::shared_ptr<GroundPlace>& before, const ModelSource& source, const int& count, const int& kind, const std::weak_ptr<Object>& world) {      // 0x05aab20
    std::shared_ptr<Ground<N>> made; createGroundInto(&made, parent, name, before, source, count, kind, world); return made;
}
// family 0x0bf29c0 _ZN3per8makeLawnEPNS_5FieldERK4NameRKNSt3__110shared_ptrINS_11GroundPlaceEEEii
__attribute__((noinline)) std::shared_ptr<Ground<531>> makeLawn(Field* parent, const Name& name, const std::shared_ptr<GroundPlace>& before, int count, int kind) {
    ModelSource source = findModel(parent->mArchive, "Lawn");
    if (!source.mMore) return {};
    std::shared_ptr<Ground<531>> made = createGround<531>(parent, name, before, source, count, kind, Manager::instance().mWorld);
    if (!isAlive(std::shared_ptr<PartOf<531>>(made))) return {};
    return made;
}
// family 0x0ba3c70 _ZN3per9makeGrassEP4NodeRKNS_4HeldERK4NameRKNSt3__110shared_ptrINS_11GroundPlaceEEEii
__attribute__((noinline)) std::shared_ptr<Ground<531>> makeGrass(Node* parent, const Held& archive, const Name& name, const std::shared_ptr<GroundPlace>& before, int count, int kind) {
    ModelSource source = findModel(archive.get(), "Grass");
    if (!source.mMore) return {};
    std::shared_ptr<Ground<531>> made = createGround<531>(parent, name, before, source, count, kind, Manager::instance().mWorld);
    if (!isAlive(std::shared_ptr<PartOf<531>>(made))) return {};
    return made;
}
USED void useLawn(Field* parent, const Name& name, const std::shared_ptr<GroundPlace>& before, int count, int kind) { makeLawn(parent, name, before, count, kind); makeLawn(parent, name, before, kind, count); }
USED void useGrass(Node* parent, const Held& archive, const Name& name, const std::shared_ptr<GroundPlace>& before, int count, int kind) { makeGrass(parent, archive, name, before, count, kind); makeGrass(parent, archive, name, before, kind, count); }
}
