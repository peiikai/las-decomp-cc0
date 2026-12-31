// build: lto
// Two containers of the scene: a map of functions by number, and the points (x, z) that are kept of what a character touches. Names are ours.
#include "engine/SceneBody.h"
#include <map>
#include <vector>

#define USED __attribute__((used))

namespace engine {
struct TreeArgs;
using TreeCall = std::function<void(TreeArgs&)>;
class TreeCalls {
public:
    ~TreeCalls();
    void* _0;
    std::map<int, TreeCall> mCalls;
};
// OPEN 0x10b9da0 _ZNSt3__16__treeINS_12__value_typeIiNS_8functionIFvRN6engine8TreeArgsEEEEEENS_19__map_value_compareIiS8_NS_4lessIiEELb1EEENS_9allocatorIS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE: the game keeps the node on the stack during the call
USED TreeCalls::~TreeCalls() {}

struct GroundPoint { float mX, mZ; };
// 0x10b93e0 _ZNSt3__16vectorIN6engine11GroundPointENS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
USED void addPoint(std::vector<GroundPoint>& points, const GroundPoint& point) { points.push_back(point); }
USED void addPoints(std::vector<GroundPoint>& points, const GroundPoint* point) { points.push_back(point[0]); points.push_back(point[1]); }
}  // namespace engine
