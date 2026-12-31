// build: lto
// Lists of weak pointers, one for each kind. Names are ours.
#include <memory>
#include <vector>

#define USED __attribute__((used))

namespace engine {
class BodyNode;
struct NodeList {
    std::vector<std::weak_ptr<BodyNode>> mNodes;
    char _18[8];
};
class NodeLists {
public:
    void add(int kind, const std::weak_ptr<BodyNode>& node) noexcept;
    NodeList mLists[1];
};
// 0x10cd630 _ZNSt3__16vectorINS_8weak_ptrIN6engine8BodyNodeEEENS_9allocatorIS4_EEE24__emplace_back_slow_pathIJRKS4_EEEvDpOT_
// 0x10cd5b0 _ZN6engine9NodeLists3addEiRKNSt3__18weak_ptrINS_8BodyNodeEEE
USED void NodeLists::add(int kind, const std::weak_ptr<BodyNode>& node) noexcept { mLists[kind].mNodes.emplace_back(node); }
USED void addAgain(std::vector<std::weak_ptr<BodyNode>>& to, const std::weak_ptr<BodyNode>& node) { to.emplace_back(node); }
}  // namespace engine
