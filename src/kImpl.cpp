#include "common.hpp"
#include "Node.hpp"
#include <thread>
#include <chrono>
#include <random>
#include <iostream>

namespace srib {

static int jitter_ms(int base) {
    static thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> d(-10, 10);
    return std::max(0, base + d(rng));
}

class BlurNode : public Node {
public:
    BlurNode() : Node("BlurNode") {}
    void process(int frameId) override {
        // simulate compute
        std::this_thread::sleep_for(std::chrono::milliseconds(jitter_ms(40)));
        // Optional: std::cout << "Blur frame " << frameId << "\n";
    }
};

class EdgeNode : public Node {
public:
    EdgeNode() : Node("EdgeNode") {}
    void process(int frameId) override {
        std::this_thread::sleep_for(std::chrono::milliseconds(jitter_ms(25)));
    }
};

class ClassifyNode : public Node {
public:
    ClassifyNode() : Node("ClassifyNode") {}
    void process(int frameId) override {
        std::this_thread::sleep_for(std::chrono::milliseconds(jitter_ms(55)));
    }
};

} // namespace srib
