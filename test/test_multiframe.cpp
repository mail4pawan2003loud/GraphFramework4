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

    graph.addEdge(blur, edge);
    graph.addEdge(edge, classify);

    int numFrames  = 10;
    int numThreads = 3;

    std::cout << "=== Multi-frame parallel demo (" << numFrames << "frames, " << numThreads << " threads) ===\n";
    Scheduler sched(graph, numThreads);
    sched.run(numFrames);

    std::cout << "Done. See trace.log and visualize with scripts/trace_visualizer.py\n";
    return 0;
}
