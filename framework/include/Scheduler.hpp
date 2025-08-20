#ifndef __SCHEDULER_HPP__
#define __SCHEDULER_HPP__

#include "Graph.hpp"
#include "ThreadPool.hpp"
#include "common.hpp"
#include <future>

namespace srib {

class Scheduler {
public:
    Scheduler(Graph& g, size_t numThreads = std::thread::hardware_concurrency())
        : graph(g), pool(numThreads) {}

    // Enqueue all nodes for each frame. This demonstrates inter-frame parallelism.
    void run(int numFrames = 1) {
        std::vector<std::future<void>> futures;
        for (int f = 0; f < numFrames; ++f) {
            for (auto* node : graph.nodes()) {
                futures.push_back(pool.enqueue([node, f]{
                    trace_begin(node->name(), f);
                    node->process(f);
                    trace_end(node->name(), f);
                }));
            }
        }
        for (auto& fut : futures) fut.get();
    }

private:
    Graph& graph;
    ThreadPool pool;
};

} // namespace srib

#endif
