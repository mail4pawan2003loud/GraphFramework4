#ifndef SCHEDULER_HPP__
#define SCHEDULER_HPP__

#include "Graph.hpp"
#include "ThreadPool.hpp"
#include <vector>
#include <future>

namespace srib {

class Scheduler {
public:
    Scheduler(Graph& g, size_t numThreads);
    ~Scheduler();

    template<class F>
    void submit(F&& f);

    void waitAll();

private:
    Graph& graph;
    ThreadPool pool;
    std::vector<std::future<void>> futures;
};

inline Scheduler::Scheduler(Graph& g, size_t numThreads) : graph(g), pool(numThreads) {}

inline Scheduler::~Scheduler() {}

template<class F>
void Scheduler::submit(F&& f) {
    futures.push_back(pool.enqueue(std::forward<F>(f)));
}

inline void Scheduler::waitAll() {
    for (auto& f : futures) {
        f.get();
    }
    futures.clear();
}

} // namespace srib

#endif // SCHEDULER_HPP__
