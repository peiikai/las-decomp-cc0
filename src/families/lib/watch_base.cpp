// build: lto
// The constructor of the behavior that watches a node (lib/watch.h). Names are guesses.
#include "lib/watch.h"

NodeWatch::NodeWatch(const Place& place, std::shared_ptr<WatchedNode> node) : Behavior(place), mNode(node) {}
