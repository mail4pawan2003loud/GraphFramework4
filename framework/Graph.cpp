#include "Graph.hpp"
#include "Node.hpp"

namespace srib {

NodeId Graph::addNode(std::shared_ptr<Node> node) {
    NodeId id = nextId++;
    nodes[id] = node;
    return id;
}

void Graph::addEdge(const Edge& edge) {
    edges.push_back(edge);
}

const std::unordered_map<NodeId, std::shared_ptr<Node>>& Graph::getNodes() const {
    return nodes;
}

const std::vector<Edge>& Graph::getEdges() const {
    return edges;
}

} // namespace srib
