#include "Graph.hpp"
#include "Scheduler.hpp"
#include "common.hpp"
#include "../src/kImpl.cpp"
#include <iostream>

using namespace srib;

int main() {
    Graph graph;
    auto* blur = new BlurNode();
    auto* edge = new EdgeNode();
    auto* classify = new ClassifyNode();

    graph.addNode(blur);
    graph.addNode(edge);
    graph.addNode(classify);

    // Demonstration edges (not used by simple scheduler yet)
    graph.addEdge(blur, edge);
    graph.addEdge(edge, classify);

    std::cout << "=== Single-frame run (3 nodes) ===\n";
    Scheduler sched1(graph, 4);
    sched1.run(1);

    std::cout << "=== Small multi-frame run (3 frames) ===\n";
    Scheduler sched2(graph, 4);
    sched2.run(3);

    std::cout << "Trace written to trace.log\n";
    return 0;
}
