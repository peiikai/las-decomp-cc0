// Nodes that hang below a node and are not actors: the constructors stand in the creating function. Names are guesses.
// Offsets from the game. Include "actor/Part.h" first.
#pragma once

bool addChild(Node* parent, Object* child);               // 0x0fa9f10

namespace per {
template <int N> struct SceneObjectOf : ItemOf<N> {                                       // type 0x1cab328
    SceneObjectOf(const NodeArg<ParentOf<N>>&);                                                // 0x0fab9d0
    virtual ~SceneObjectOf();
};
template <int N> struct SceneNodeOf : SceneObjectOf<N> {                                  // vtable 0x1c31358
    SceneNodeOf(const NodeArg<ParentOf<N>>& arg) : SceneObjectOf<N>(arg), mParent(std::shared_ptr<ParentOf<N>>(arg.parent)) {}
    ~SceneNodeOf();
    std::weak_ptr<ParentOf<N>> mParent;                                                        // 0x48
};
}
