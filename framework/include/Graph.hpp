#ifndef __GRAPH_HPP__
#define __GRAPH_HPP__

#include <vector>
#include "Node.hpp"
#include "Edge.hpp"

namespace srib {

class Graph {
public:
    void addNode(Node* node) { nodes_.push_back(node); }
    void addEdge(Node* src, Node* dst) { edges_.push_back({src, dst}); }

    const std::vector<Node*>& nodes() const { return nodes_; }
    const std::vector<Edge>& edges() const { return edges_; }

private:
    std::vector<Node*> nodes_;
    std::vector<Edge> edges_;
};

} // namespace srib

#endif
