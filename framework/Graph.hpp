#ifndef GRAPH_HPP__
#define GRAPH_HPP__

#include <vector>
#include <memory>
#include <unordered_map>

namespace srib {

using NodeId = int;

struct Edge {
    NodeId src;
    NodeId dst;
};

class Node;

class Graph {
public:
    NodeId addNode(std::shared_ptr<Node> node);
    void addEdge(const Edge& edge);
    const std::unordered_map<NodeId, std::shared_ptr<Node>>& getNodes() const;
    const std::vector<Edge>& getEdges() const;

private:
    NodeId nextId = 0;
    std::unordered_map<NodeId, std::shared_ptr<Node>> nodes;
    std::vector<Edge> edges;
};

} // namespace srib

#endif // GRAPH_HPP__
